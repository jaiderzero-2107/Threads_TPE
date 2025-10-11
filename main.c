#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> // The primary header for all Windows API functions

#include "file_generator.h"
#include "data_processor.h"
#include "api_simulator.h"

#define NUM_THREADS 5

// Windows MUTEXES
HANDLE read_lock;
HANDLE log_lock;

DWORD WINAPI parallel_function(LPVOID lpParam) {
    const long thread_id = (long)lpParam;
    // printf("[Thread %ld] Starting work.\n", thread_id);

    while (1) {
        DataEntry current_entry;
        int read_result;

        // Critical Section 1: Reading from the file (Windows Mutex)
        WaitForSingleObject(read_lock, INFINITE); // Equivalent to pthread_mutex_lock
        read_result = read_next_entry(&current_entry);
        ReleaseMutex(read_lock); // Equivalent to pthread_mutex_unlock

        if (read_result == 0) {
            printf("[Thread %ld] No more data to read. Exiting.\n", thread_id);
            break;
        } else if (read_result == -1) {
            fprintf(stderr, "[Thread %ld] Error reading from file. Exiting.\n", thread_id);
            break;
        }

        // The "API Call"
        // printf("[Thread %ld] Processing ID %d...\n", thread_id, current_entry.id);
        char* json_response = simulate_api_call(current_entry.id, current_entry.value, current_entry.name);

        if (json_response == NULL) {
            fprintf(stderr, "[Thread %ld] API call failed for ID %d.\n", thread_id, current_entry.id);
            continue;
        }


        // Critical Section 2: Writing to the log file (Windows Mutex) ---
        WaitForSingleObject(log_lock, INFINITE);
        log_entry(current_entry.id, thread_id, json_response);
        ReleaseMutex(log_lock);

        free(json_response);
    }
    return 0;
}

int enrichment_process(int num_lines) {

    printf("[P1-Child] Starting parallel enrichment with %d threads.\n", NUM_THREADS);

    if (!open_processor()) return 1;

    // Initialize Windows Mutexes
    read_lock = CreateMutex(NULL, FALSE, NULL);
    log_lock = CreateMutex(NULL, FALSE, NULL);
    if (read_lock == NULL || log_lock == NULL) {
        fprintf(stderr, "[P1-Child] Mutex creation failed. Exiting.\n");
        return 1;
    }

    HANDLE threads[NUM_THREADS];
    for (long i = 0; i < NUM_THREADS; i++) {
        threads[i] = CreateThread(NULL, 0, parallel_function, (LPVOID)i, 0, NULL);
        if (threads[i] == NULL) {
            fprintf(stderr, "[P1-Child] Failed to create thread %ld.\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    WaitForMultipleObjects(NUM_THREADS, threads, TRUE, INFINITE);

    printf("\n[P1-Child] All %d worker threads have finished.\n", NUM_THREADS);

    // Clean up handles
    for(int i = 0; i < NUM_THREADS; i++) {
        CloseHandle(threads[i]);
    }
    CloseHandle(read_lock);
    CloseHandle(log_lock);
    close_processor();

    printf("[P1-Child] Enrichment process finished successfully.\n");
    return 0; // Success code
}

int main(int argc, char *argv[]) {
    // --- Child Process Detection ---
    // If the program is launched with a specific argument, it acts as the child (P1).
    if (argc == 3 && strcmp(argv[1], "--child") == 0) {
        int num_lines = atoi(argv[2]);
        return enrichment_process(num_lines);
    }

    // --- Parent Process (P0) Execution ---
    int n = 10000;
    // printf("Enter the number of lines to generate in data.txt: ");
    // if (scanf("%d", &n) != 1 || n <= 0) {
    //     printf("Invalid input.\n");
    //     return 1;
    // }
    create_file(n);
    srand((unsigned int)time(NULL));

    // --- Time Measurement Setup (Windows Version) ---
    LARGE_INTEGER frequency, start_time, end_time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start_time);

    // --- Create Child Process ---
    char command_line[256];
    sprintf(command_line, "%s --child %d", argv[0], n); // e.g., "app.exe --child 500"

    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    if (!CreateProcess(NULL, command_line, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        fprintf(stderr, "CreateProcess failed (%lu).\n", GetLastError());
        return 1;
    }

    printf("[P0-Parent] Created child process P1 with PID: %lu.\n", pi.dwProcessId);
    printf("[P0-Parent] Waiting for P1 to finish...\n");

    // Wait for the child process to exit
    WaitForSingleObject(pi.hProcess, INFINITE);

    QueryPerformanceCounter(&end_time);

    // Get the exit code of the child process
    DWORD exit_code;
    GetExitCodeProcess(pi.hProcess, &exit_code);

    // Elapsed time
    double elapsed_time = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart;

    printf("\n--------------------------------------------------\n");
    printf("[P0-Parent] Child process P1 took %.4f seconds to complete.\n", elapsed_time);
    printf("--------------------------------------------------\n");

    if (exit_code == 0) {
        printf("[P0-Parent] Child process P1 finished successfully.\n");
    } else {
        fprintf(stderr, "[P0-Parent] Child process P1 finished with error code: %lu.\n", exit_code);
    }

    // Clean up process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    printf("[P0-Parent] Parent process is now complete.\n");
    return 0;
}