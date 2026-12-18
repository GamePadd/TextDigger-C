#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"
#include "search.h"

int main(int argc, char **argv) {	
	if (argc < 3) {
		printf("No directory path or text to search\n");
		return 1;
	}
	
	recursive_search(argv[1], argv[2], find_substr_file);
	return 0;
}
