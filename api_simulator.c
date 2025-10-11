#include "api_simulator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tgmath.h>

// This function is designed to be slow and keep the CPU busy. It simulates a complex, CPU-bound calculation.
static void perform_heavy_computation(int value, const char* name) {

    volatile double result = 1.0;

    // The number of iterations controls how long this takes.
    int iterations = 50000 + (value % 10000);

    for (int i = 0; i < iterations; i++) {
        // Perform some meaningless but computationally intensive work.
        result *= sin(i) * cos(value);
        result /= 2.0;
        result += 1.0;
    }
}


char* simulate_api_call(int id, int value, const char* name) {

    /*printf("--- Simulated API Response ---\n");
    printf("{\n");
    printf("  \"id\": %d,\n", id);
    printf("  \"info\": {\n");
    printf("    \"value\": %d,\n", value);
    printf("    \"name\": \"%s\"\n", name);
    printf("  }\n");
    printf("}\n\n");*/

    // CPU intensive function to force the process to be CPU - bound
    perform_heavy_computation(value, name);
    // --- END OF PARALLEL WORK ---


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