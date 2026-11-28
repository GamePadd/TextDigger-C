#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int print_file_data(const char* path) {
	FILE *fp = fopen(path, "r");
	
	if (fp == NULL) {
		perror(path);
		return 1;
	}
	
	int buffer_size = 2048;
	char* buffer = malloc(buffer_size);
	if(buffer == NULL) {
		perror("Buffer allocation error: ");
		fclose(fp);
		return 2;
	}
	
	while (fgets(buffer, buffer_size, fp) != NULL) {
		fputs(buffer, stdout);
	}
	
	free(buffer);
	fclose(fp);
	return 0;
}
