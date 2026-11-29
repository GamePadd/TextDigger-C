#ifndef SEARCH_H
#define SEARCH_H

typedef 	struct search_result_t search_result_t;
typedef 	search_result_t* sr_handle_t;

typedef 	sr_handle_t (*search_func)(char*,const char*);

sr_handle_t search_result_create_found(const char *path, int code, int str_num, int char_num);
void 		search_result_destroy(sr_handle_t result);

sr_handle_t find_substr_file(char *file_path, const char *sub_str);

void 		print_search_result(const sr_handle_t result);
void 		recursive_search(const char *path, const char* str_to_search, search_func callback);

#endif
