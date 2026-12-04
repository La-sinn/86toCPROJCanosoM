#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <math.h>

extern int calculate_acceleration(double intial_velocity, double final_velocity, double time);

double rand_double_range(double min, double max) {
	return min + (double)rand() / RAND_MAX * (max - min);
}

int main() {	
	int rows[] = {10, 100, 1000, 10000, 100000, 1000000, 5000000, 7500000, 10000000};
	double* avg_time_asm = malloc(sizeof(rows) / sizeof(rows[0]) * sizeof(double));
	double* avg_time_c = malloc(sizeof(rows) / sizeof(rows[0]) * sizeof(double));
	int seed = 1;
	int runs = 50;
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	// The lion does not concern himself with input safety

	double test_iv = 0.0;
	double test_fv = 62.5;
	double test_time = 10.1;

	if (calculate_acceleration(test_iv, test_fv, test_time) != 2) {
		printf("%d", calculate_acceleration(test_iv, test_fv, test_time));
		printf("Output mismatch");
		return -1;
	}

	for (int i = 0; i < (sizeof(rows) / sizeof(rows[0])); i++) {

		int row = rows[i];

		double* input = (double*) malloc(row * 3 * sizeof(double));
		int* output = (int*) malloc(row * sizeof(int));
		int* output_check = (int*) malloc(row * sizeof(int));

		if (input == NULL || output == NULL || output_check == NULL) {
			printf("Malloc failed \n");
			free(input);
			free(output);
			free(output_check);
			return -1;
		}

		srand(seed);

		for (int j = 0; j < row; j++) {

			input[j * 3] = rand_double_range(0.0, 100.0);
			input[j * 3 + 1] = rand_double_range(input[j * 3], 300.0);
			input[j * 3 + 2] = rand_double_range(0.000001, 200.0);

		}

		LONGLONG total_ticks_c = 0;
		
		for (int j = 0; j < runs; j++) {
			LARGE_INTEGER start, end;
			QueryPerformanceCounter(&start);

			for (int k = 0; k < row; k++) {
					output_check[k] = (int)lrint((input[k * 3 + 1] - input[k * 3]) * 1000.0 / 3600.0 / input[k * 3 + 2]);
			}

			QueryPerformanceCounter(&end);
			total_ticks_c += (end.QuadPart - start.QuadPart);
		}

		double avg_ticks_c = (double)total_ticks_c / (double)runs;
		avg_time_c[i] = (avg_ticks_c * 1000.0) / (double)freq.QuadPart;

		LONGLONG total_ticks_asm = 0;

		for (int j = 0; j < runs; j++) {
			LARGE_INTEGER start, end;
			QueryPerformanceCounter(&start);

			for (int k = 0; k < row; k++) {
				output[k] = calculate_acceleration(input[k * 3], input[k * 3 + 1], input[k * 3 + 2]);
			}

			QueryPerformanceCounter(&end);
			total_ticks_asm += (end.QuadPart - start.QuadPart);
		}

		double avg_ticks_asm = (double)total_ticks_asm / (double)runs;
		avg_time_asm[i] = (avg_ticks_asm * 1000.0) / (double)freq.QuadPart;

		
		if (memcmp(output, output_check, sizeof(int) * row) != 0) {
			printf("Correctness check FAILED for row %d\n", rows[i]);
			return -1;
		}
		printf("Rows: %d - Correctness check PASSED\n", rows[i]);

		if (i < 4) {

			for (int j = 0; j < row; j++) {
				printf("%d\n", output[j]);
			}
		}

		free(input);
		free(output);
		free(output_check);
	}

	for (int i = 0; i < (sizeof(rows) / sizeof(rows[0])); i++) {
		printf("Rows: %d, Average Time (ASM): %f ms\n", rows[i], avg_time_asm[i]);
		printf("Rows: %d, Average Time (C): %f ms\n", rows[i], avg_time_c[i]);
		printf("Time difference (C - ASM): %lf ms\n", avg_time_c[i] - avg_time_asm[i]);
	}

	free(avg_time_asm);
	free(avg_time_c);

	return 0;
}