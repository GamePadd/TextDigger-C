#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "search.h"
#include "dfns.h"

typedef struct search_result_t {
	char path[PATH_MAX];
	int code;
	int str_num;
	int char_num;
} search_result_t;

sr_handle_t search_result_create_found(const char *path, int code, int str_num, int char_num) {
	sr_handle_t result = malloc(sizeof(search_result_t));
	
	if(result == NULL) {
		return NULL;
	}
	
	strcpy(result->path, path);
	result->code = code;
	result->str_num = str_num;
	result->char_num = char_num;
	
	return result;
}

void search_result_destroy(sr_handle_t handle) {
	free(handle);
}

sr_handle_t find_substr_file(char *file_path, const char *sub_str) {
	int code = 0;
	int str_num = 0;
	int char_num = 0;
	return NULL; //Затычка
}

void print_search_result(const sr_handle_t result) {
	if (result == NULL || result->code == 0) { return; }
	printf("Found sub string in file %s, string %d, char %d\n", result->path, result->str_num, result->char_num);
}

void recursive_search(const char *path, const char* str_to_search, search_func callback) {
	//Remake
}

