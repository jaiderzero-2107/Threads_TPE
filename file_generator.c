#include "file_generator.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void generate_random_string(char *str, int length) {

    static const char charset[] = "abcdefghijklmnopqrstuvwxyz";

    for (int i = 0; i < length; ++i) {
        int key = rand() % (sizeof(charset) - 1);
        str[i] = charset[key];
    }

    str[length] = '\0';
}

void create_file(int n) {

    FILE *fptr = fopen("list_ids.txt", "w");

    if (fptr == NULL) {
        perror("Error opening file for writing");
        exit(1);
    }

    for (int i = 1; i <= n; i++) {
        int random_value = 100 + rand() % 1000;
        char random_name[10];
        generate_random_string(random_name, 9);
        fprintf(fptr, "%d %d %s\n", i, random_value, random_name);
    }

    fclose(fptr);
    printf("File 'list_ids.txt' with %d lines created successfully.\n\n", n);

}