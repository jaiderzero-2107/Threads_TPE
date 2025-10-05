#include "api_simulator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Include the windows header for the Sleep() function
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif


char* simulate_api_call(int id, int value, const char* name) {

    /*printf("--- Simulated API Response ---\n");
    printf("{\n");
    printf("  \"id\": %d,\n", id);
    printf("  \"info\": {\n");
    printf("    \"value\": %d,\n", value);
    printf("    \"name\": \"%s\"\n", name);
    printf("  }\n");
    printf("}\n\n");*/

    // --- PARALLEL WORK SIMULATION ---
    //
    // This is the key change. We add a small, random delay to simulate
    // a real network call or heavy computation. The delay is in milliseconds.
    // A random delay between 1 and 10 milliseconds is enough to see the effect.
    //
#if defined(_WIN32) || defined(_WIN64)
    Sleep(1 + rand() % 10); // Windows-specific sleep
#else
    // POSIX equivalent for reference
    // usleep((1 + rand() % 10) * 1000);
#endif
    //
    // --- END OF SIMULATION ---

    // JSON string to return
    char* json_string = (char*)malloc(256 * sizeof(char));
    if (json_string == NULL) {
        perror("Failed to allocate memory for JSON string");
        return NULL;
    }

    // Use sprintf to format the data into the allocated string
    sprintf(json_string, "{\"id\": %d, \"valor\": {\"value\": %d, \"nome\": \"%s\"}}",
            id, value, name);

    return json_string;

}