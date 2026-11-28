#ifndef SEARCH_H
#define SEARCH_H

typedef struct search_result_t search_result_t;
typedef search_result_t (*search_func)(char*,const char*);

search_result_t find_substr_file(char *file_path, const char *sub_str);
void print_search_result(const search_result_t *result);
void recursive_search(const char *path, const char* str_to_search, search_func callback);

#endif
