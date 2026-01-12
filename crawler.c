#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "bag.h"
#include "crawler.h"
#include "pagedir.h"
#include "hashtable.h"
#include "curl.h"
#include "url.h"

typedef struct webpage_t webpage_t;
typedef struct bag_t bag_t;
typedef struct set_t set_t;
typedef struct hashtable_t hashtable_t;

static void pageScan(webpage_t *page, bag_t *pagesToCrawl, hashtable_t *pagesSeen);

/**
 * Fetches HTML from a URL.
 */
static char* fetchPage(char *url) {
        // char *html = download(url, NULL);
        return download(url, NULL);
}

/**
 * Parses command-line arguments, placing the corresponding values into the pointer arguments seedURL,
 * pageDirectory and maxDepth. argc and argv should be passed in from the main function.
 */
static void parseArgs(const int argc, char *argv[], char **seedURL, char **pageDirectory, int *maxDepth) {
	// Given arguments from the command line, extract them into the function parameters; return only if successful.
	
	// check number of parameters
	if (argc > 4) {
		fprintf(stderr, "too many params! expecing %d but recieved %d.\n", 3, argc);
		exit(1);
	}

	// initialize variables
	*seedURL = argv[1];
	*pageDirectory = argv[2];
	
	char *end;
        *maxDepth = strtol(argv[3], &end, 10); // atoi makes string into integer

        if (*end != '\0') {
                fprintf(stderr, "Invalid maxDepth: %s\n", argv[3]);
                exit(1);
        }

	// check if anything is null
	if (maxDepth == NULL || pageDirectory == NULL || seedURL == NULL) {
		fprintf(stderr, "none of the parameters should be null\n");
		exit(1);
	}

	// validate url
	char* test_html = fetchPage(*seedURL);
	if (test_html == NULL) {
		fprintf(stderr, "invalid url!\n");
		exit(1);
	}
	free(test_html);

	// for (existing) pageDirectory, call pagedir_init()
	pagedir_init(*pageDirectory);

	// for maxDepth, ensure it is an integer in specified range [0 … 10]
	if (*maxDepth < 0 || *maxDepth > 10) {
		fprintf(stderr, "maxDepth is not in bounds [0, 10]\n");
		exit(1);
	}
	// if any trouble is found, print an error to stderr and exit non-zero.
}

/**
 * Crawls webpages given a seed URL, a page directory and a max depth.
 */
static void crawl(char *seedURL, char *pageDirectory, const int maxDepth) {
	// Do the real work of crawling from seedURL to maxDepth and saving pages in pageDirectory.
	seedURL = strdup(seedURL);
	if (seedURL == NULL) {
		fprintf(stderr, "ran out of memory!");
		exit(1);
	}
	
	// initialize the hashtable and add the seedURL
	hashtable_t *pagesSeen = hashtable_new(256);
	if (pagesSeen == NULL) {
		fprintf(stderr, "ran out of memory!");
		exit(1);
	}
	hashtable_insert(pagesSeen, seedURL, NULL);

	// initialize the bag and add a webpage representing the seedURL at depth 0
	bag_t* pages = bag_new();
	if (pages == NULL) {
		fprintf(stderr, "ran out of memory!");
		exit(1);
	}
	
	webpage_t* seed_webpage = malloc(sizeof(webpage_t));
	if (seed_webpage == NULL) {
		fprintf(stderr, "ran out of memory!");
		exit(1);
	}
	
	seed_webpage->url = seedURL;
	seed_webpage->html = fetchPage(seedURL);
	if (seed_webpage->html == NULL) {
		fprintf(stderr, "ran out of memory!");
		exit(1);
	}
	seed_webpage->depth = 0;
	seed_webpage->next = NULL;

	bag_insert(pages, seed_webpage);

	// initialize the documentID
	int documentID = 1;

	// while bag is not empty:
	while (pages->head != NULL) {
		// pull a webpage from the bag
		webpage_t* curr_page = pages->head;
		
		// pause for one second
		sleep(1);

		// fetch the HTML for that webpage
		printf("%d Fetched: %s\n", curr_page->depth, curr_page->url);
		char* curr_page_html = fetchPage(curr_page->url);

		// if fetch was successful:
		if (curr_page_html != NULL) {
			free(curr_page_html);
			// save the webpage to pageDirectory
			if (curr_page->depth <= maxDepth) {
				pagedir_save(curr_page, pageDirectory, documentID);
				documentID += 1;
				// if the webpage is not at maxDepth:
				//printf("curr page depth = %d, max depth = %d\n", curr_page->depth, maxDepth);
				if ((curr_page->depth < maxDepth) || (curr_page->depth == 0 && maxDepth == 0)) {
					// pageScan that HTML
					printf("%d Scanning: %s\n", curr_page->depth, curr_page->url);
					pageScan(curr_page, pages, pagesSeen);
				}
			}
		} else {
			fprintf(stderr, "ran out of memory!");
			exit(1);
		}
		// delete that webpage
		bag_delete_head(pages);
	}

	// delete the hashtable
	hashtable_delete(pagesSeen, NULL);
	// delete the bag
	bag_delete(pages);
}

/**
 * Scans a webpage for URLs.
 */
static void pageScan(webpage_t *page, bag_t *pagesToCrawl, hashtable_t *pagesSeen) {
	// Given a webpage, scan the given page to extract any links (URLs), ignoring non-internal URLs

	// get a list of all the urls
	char *html = fetchPage(page->url);		
	if (html == NULL) {
		fprintf(stderr, "out of memory!");
		exit(1);
	}

	char *tag = "<a href=\"";
	// search for tag beginning in html!
	char *start = strstr(html, tag);

	char* end;
	char* extracted_url;
	char* normalized_url;

	// while there is another URL in the page:
	while (start != NULL) {
		// start to end is the whole string!!
		start += strlen(tag); // move start past first link
		end = strchr(start, '\"'); // look for end quotes after initial tag
		
		if (end != NULL) {
			// extract the url!
			extracted_url = strndup(start, end - start); // -1 for the ending / in url
			if (extracted_url == NULL) {
                               	fprintf(stderr, "ran out of memory!");
                        	exit(1);
                        }

			// normalize the url!
			normalized_url = normalizeURL(page->url, extracted_url);
			free(extracted_url);

			if (normalized_url != NULL) {
				// delete everything after # if present in url
				char* hash_pos = strchr(normalized_url, '#');
                		if (hash_pos != NULL) {
                    			*hash_pos = '\0';
                		}
				
				// if that URL is internal:
				printf("%d    Found: %s\n", page->depth, normalized_url);

				if (isInternalURL(page->url, normalized_url)) {
                			// insert the webpage into the hashtable
					if (hashtable_insert(pagesSeen, normalized_url, NULL)) {
                        		// if that succeeded:
                                		// create a webpage_t for it
						webpage_t* webp = malloc(sizeof(webpage_t)); 
						if (webp == NULL) {
							fprintf(stderr, "ran out of memory!");
							exit(1);
						}
						
						webp->url = normalized_url;
						webp->html = fetchPage(normalized_url);
						webp->depth = page->depth + 1;
						webp->next = NULL;

                                		// insert the webpage into the bag
						bag_insert(pagesToCrawl, webp);
						printf("%d    Added: %s\n", page->depth, webp->url);
					} else {
						printf("%d  IgnDupl: %s\n", page->depth, normalized_url);
						free(normalized_url);
					}
				} else {
					printf("%d IgnExtrn: %s\n", page->depth, normalized_url);
					free(normalized_url);
				}
			} else {
				fprintf(stderr, "ran out of memory!");
				exit(1);
			}
		}
		// iterate start
		start = strstr(end, tag);
	}
	// free html
	free(html);
}

int main(const int argc, char *argv[]) {
	// Fill in with your implementation
	// simply calls parseArgs and crawl, then exits zero.
	if (argc < 4) {
		fprintf(stderr, "too few parameters!");
		exit(1);
	}

	char* seedURL;
	char* pageDirectory;
	int maxDepth;

	parseArgs(argc, argv, &seedURL, &pageDirectory, &maxDepth);
	crawl(seedURL, pageDirectory, maxDepth);
	return 0;
}
