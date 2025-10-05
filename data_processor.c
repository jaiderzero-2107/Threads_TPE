#include "data_processor.h"
#include <stdio.h>
#include <time.h>

static FILE *data_fptr = NULL;
static FILE *log_fptr = NULL;

int open_processor(void) {

    if (data_fptr != NULL) return 1;
    data_fptr = fopen("list_ids.txt", "r");

    if (data_fptr == NULL) {
        perror("Error opening list_ids.txt");
        return 0;
    }

    log_fptr = fopen("logs.txt", "a");

    if (log_fptr == NULL) {
        perror("Error opening logs.txt");
        fclose(data_fptr);
        data_fptr = NULL;
        return 0;
    }

    return 1;
}

void close_processor(void) {

    if (data_fptr) fclose(data_fptr);
    if (log_fptr) fclose(log_fptr);

    data_fptr = NULL;
    log_fptr = NULL;

    printf("\n--- Processor closed successfully. ---\n");

}

// Reads one line atomically
int read_next_entry(DataEntry *entry) {

    if (!data_fptr) return -1;

    if (fscanf(data_fptr, "%d %d %s", &entry->id, &entry->value, entry->name) == 3) {

        return 1; // Success
    }

    return 0; // EOF
}

// Writes one log entry atomically
void log_entry(int id, long thread_id, const char* json_response) {

    if (!log_fptr) return;

    char time_str[20];
    time_t now = time(NULL);

    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Log format: <timestamp>, <processed_id>, <thread_id>, <json>
    fprintf(log_fptr, "%s, %d, %ld, %s\n", time_str, id, thread_id, json_response);

}