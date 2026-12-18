#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "search.h"
#include "dfns.h"

typedef struct search_result_t {
	char path[MAX_PATH];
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
	
	FILE* fp = fopen(file_path, "rb"); //to POSIX
	
	if (fp == NULL) {
		perror(file_path);
		return NULL;
	}
	
	char* buffer = malloc(BUFFER_SIZE);
	
	if(buffer == NULL) {
		fclose(fp);
		perror("Buffer allocation error: ");
		return NULL;
	}
	
	while(fgets(buffer, BUFFER_SIZE, fp) != NULL) {
		++str_num;
		char *strstr_find_result = strstr(buffer, sub_str);
		if(strstr_find_result == NULL) { continue; }
		code = 1;
		char_num = strstr_find_result - buffer;
		break;
	}
	
	if (code == 0) {
		free(buffer);
		fclose(fp);
		return NULL;
	}
	
	sr_handle_t result = search_result_create_found(file_path,code,str_num,char_num);
	if (result == NULL) { 
		free(buffer);
		fclose(fp);
		return NULL; 
	}
	
	free(buffer);
	fclose(fp);
	return result;
}

void print_search_result(const sr_handle_t result) {
	if (result == NULL || result->code == 0) { return; }
	printf("Found sub string in file %s, string %d, char %d\n", result->path, result->str_num, result->char_num);
}

void recursive_search(const char *path, const char* str_to_search, search_func callback) {
	char star_path[MAX_PATH];
	snprintf(star_path, MAX_PATH,"%s\\*", path);
	
	WIN32_FIND_DATA FindFileData; //to POSIX
	HANDLE hFind = FindFirstFile(star_path, &FindFileData); //to POSIX
	
	char full_path[MAX_PATH];
	
	if (hFind == INVALID_HANDLE_VALUE) {
		printf("FindFirstFile error: %lu", GetLastError());
		return;
	} //to POSIX
	
	do {
		if (strcmp(FindFileData.cFileName, ".") == 0 || 
			strcmp(FindFileData.cFileName, "..") == 0) {
			continue;
		} //to POSIX

		
		if (FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			snprintf(full_path, MAX_PATH, "%s\\%s", path, FindFileData.cFileName);
			DEBUG_PRINT("Found directory: %s\n", full_path);
			recursive_search(full_path, str_to_search, callback);
		} //to POSIX
		else {
			DEBUG_PRINT("Found file: %s\n", FindFileData.cFileName);
			snprintf(full_path, MAX_PATH, "%s\\%s", path, FindFileData.cFileName);
			sr_handle_t search_result = callback(full_path, str_to_search);
			if (search_result == NULL) { continue; }
			print_search_result(search_result);
			search_result_destroy(search_result);
		}
	}
	while (FindNextFile(hFind, &FindFileData)); //to POSIX
	FindClose(hFind); //to POSIX
}
