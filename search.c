#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "search.h"
#include "dfns.h"

typedef struct search_result_t {
	char path[MAX_PATH];
	int code;
	int str_num;
	int char_num;
} search_result_t;

search_result_t find_substr_file(char *file_path, const char *sub_str) {
	search_result_t result = {"", 0,0,0}; // 0 - no found, 1 - found substr
	strncpy(result.path, file_path, MAX_PATH-1);
	result.path[MAX_PATH-1] = '\0';
	
	FILE* fp = fopen(file_path, "rb");
	
	if (fp == NULL) {
		perror(file_path);
		return result;
	}
	
	char* buffer = malloc(BUFFER_SIZE);
	
	if(buffer == NULL) {
		fclose(fp);
		perror("Buffer allocation error: ");
		return result;
	}
	
	while(fgets(buffer, BUFFER_SIZE, fp) != NULL) {
		++result.str_num;
		char *strstr_find_result = strstr(buffer, sub_str);
		if(strstr_find_result == NULL) { continue; }
		result.code = 1;
		result.char_num = strstr_find_result - buffer;
		break;
	}
	
	free(buffer);
	fclose(fp);
	return result;
}

void print_search_result(const search_result_t *result) {
	if (result->code == 0) {return;}
	printf("Found sub string in file %s, string %d, char %d\n", result->path, result->str_num, result->char_num);
}

void recursive_search(const char *path, const char* str_to_search, search_func callback) {
	char star_path[MAX_PATH];
	snprintf(star_path, MAX_PATH,"%s\\*", path);
	
	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(star_path, &FindFileData);
	
	char* full_path = malloc(MAX_PATH);
	
	if (full_path == NULL) {
		if(hFind == INVALID_HANDLE_VALUE) FindClose(hFind);
		return;
	}
	
	if (hFind == INVALID_HANDLE_VALUE) {
		printf("FindFirstFile error: %lu", GetLastError());
		FindClose(hFind);
		free(full_path);
		return;
	}
	
	do {
		if (FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY 
			&& strcmp(FindFileData.cFileName, ".") != 0
			&& strcmp(FindFileData.cFileName, "..") != 0) {
			snprintf(full_path, MAX_PATH, "%s\\%s", path, FindFileData.cFileName);
			DEBUG_PRINT("Found directory: %s\n", full_path);
			recursive_search(full_path, str_to_search, callback);
		}
		else if (strcmp(FindFileData.cFileName, ".") != 0 &&
				 strcmp(FindFileData.cFileName, "..") != 0){
			DEBUG_PRINT("Found file: %s\n", FindFileData.cFileName);
			snprintf(full_path, MAX_PATH, "%s\\%s", path, FindFileData.cFileName);
			search_result_t search_result = callback(full_path, str_to_search);
			print_search_result(&search_result);
		}
	}
	while (FindNextFile(hFind, &FindFileData));
	free(full_path);
	FindClose(hFind);
}
