#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H

// Struct to hold the data for one entry
typedef struct {
    int id;
    int value;
    char name[20];
} DataEntry;

int open_processor(void);
void close_processor(void);

// Reads the next single entry from data.txt. CRITICAL SECTION.
int read_next_entry(DataEntry *entry);

// Logs a single API response to the log file. CRITICAL SECTION.

void log_entry(int id, long thread_id, const char* json_response);

#endif // DATA_PROCESSOR_H