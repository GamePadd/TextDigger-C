#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"
#include "search.h"

int main(int argc, char **argv) {
	if (argc < 2) {
		printf("No directory path or text to search");
		return 1;
	}
	
	return print_file_data(argv[1]);
}
