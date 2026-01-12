#include "pagedir.h"
#include "bag.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <dirent.h>

typedef struct webpage_t webpage_t;

/**
 * Initializes the page directory so that webpages can be saved in it.
 * Returns true if initialization succeeded, false otherwise.
 */
bool pagedir_init(const char *pageDirectory) {
	// check if pageDirectory exists
	DIR* dir = opendir(pageDirectory);
	if (dir == NULL) {
		fprintf(stderr, "Directory %s does not exist.\n", pageDirectory);
		return false;
	}
	closedir(dir);

	// create crawler file in pageDirectory
	char crawlerFile[1000];
	// snprintf (buffer, max size, format, ...) 
	snprintf(crawlerFile, sizeof(crawlerFile), "%s/.crawler", pageDirectory);
	
	// create file (which is pageDirectory/.crawler) if it doesn't exist!
	FILE *file = fopen(crawlerFile, "w");
	if (file == NULL) {
        	fprintf(stderr, "Can't create file %s.\n", crawlerFile);
        	return false;
    	}

	fclose(file);
	return true;
}

/**
 * Saves a given webpage to a given page directory with a given document ID.
 */
void pagedir_save(const webpage_t *page, const char *pageDirectory, const int documentID) {
	// Create the filename for the page
    	char webpFile[1000];
    	snprintf(webpFile, sizeof(webpFile), "%s/%d", pageDirectory, documentID);

    	// create file (which is pageDirectory/documentID) if it doesn't exist!
    	FILE *file = fopen(webpFile, "w");
    	if (file == NULL) {
        	fprintf(stderr, "Can't create file %s.\n", webpFile);
        	exit(1);
    	}

	// write url, depth, and content to file
	fprintf(file, "%s\n", page->url);
	fprintf(file, "%d\n", page->depth);
	fprintf(file, "%s", page->html);

	fclose(file);	
}

/* int main() {
	pagedir_init("pageDirectory");
	return 0;
}*/
