#ifndef SEARCH_H
#define SEARCH_H

typedef struct search_result_t search_result_t;
typedef search_result_t (*search_func)(const char*,const char*);

search_result_t find_substr_file(FILE* fp, const char *sub_str);
void recursive_search(const char *path, search_func callback);

#endif
