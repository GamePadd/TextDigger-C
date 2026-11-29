#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"
#include "dfns.h"

int print_file_data(const char* path) {
	FILE *fp = fopen(path, "rb");
	
	if (fp == NULL) {
		perror(path);
		return 1;
	}
	
	char* buffer = malloc(BUFFER_SIZE);
	if(buffer == NULL) {
		fclose(fp);
		perror("Buffer allocation error: ");
		return 2;
	}
	
	while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
		fputs(buffer, stdout);
	}
	
	free(buffer);
	fclose(fp);
	return 0;
}
