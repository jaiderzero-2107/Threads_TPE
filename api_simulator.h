#ifndef API_SIMULATOR_H
#define API_SIMULATOR_H

/*
 This function takes data, formats it into a compact JSON string,
 and prints a user-friendly version to the console to simulate the API output.
*/
char* simulate_api_call(int id, int value, const char* name);

#endif // API_SIMULATOR_H