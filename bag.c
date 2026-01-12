#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "bag.h"

/* newitem: create new item from params */
/*static webpage_t *newitem(char *url, char *html, size_t length, int depth)
{
	webpage_t *newp;

	newp = (webpage_t *) malloc(sizeof(webpage_t));
	newp->url = url;
	newp->html = html;
	newp->length = length;
	newp->depth = depth;
	newp->next = NULL;
	return newp;
}*/

/* lookup: sequential search for name in listp */
static webpage_t *lookup(webpage_t *listp, char *url)
{
	for ( ; listp != NULL; listp = listp->next)
		if (strcmp(url, listp->url) == 0)
			return listp;
	return NULL;	/* no match */
}

// my own code
/* typedef struct bag_t {
	webpage_t *head;
} bag_t;*/

/* Create a new (empty) bag; return NULL if error. */
bag_t* bag_new(void) {
	bag_t *new_bag = (bag_t *) malloc(sizeof(bag_t));

	// return NULL if error
	if (new_bag == NULL) {
		return NULL;
	} 

	new_bag->head = NULL;
	return new_bag;
}

/* Insert item, identified by a key (string), into the given bag.
 * The key string is copied for use by the bag.
 * Return false if key exists, any parameter is NULL, or error;
 * return true iff new item was inserted.
 */
bool bag_insert(bag_t *bag, webpage_t *webpage) {
	// check null
	if (bag == NULL || webpage == NULL) {
		return false;
	}

	// check if bag is just made
	if (bag->head == NULL) {
		//printf("bag head is webpage %s\n", webpage->url);
		bag->head = webpage;
		return true;
	}

	// return true iff new item was inserted
	webpage_t *curr = bag->head;
	while (curr->next != NULL) {
		curr = curr->next;
	}
	
	// last item's next value is webpage, basically a queue!!
	curr->next = webpage;
	//printf("bag head next is webpage (%s -> %s)\n", curr->url, webpage->url);

	return true;
}

/* Return the target webpage
 * return NULL if bag is NULL, url is NULL, or url is not found.
 */
webpage_t *bag_find(bag_t *bag, char *url) {
	// check if bag or url is NULL
	if (bag == NULL || url == NULL) {
		return NULL;
	}
	
	// loopkup returns value at key
	webpage_t *target = lookup(bag->head, (char*)url);
	
	// check if key is not found
	if (target == NULL) {
		return NULL;
	} 
	return (target);
}

/* Delete the whole bag; ignore NULL bag.
 * Provide a function that will delete each item (may be NULL).
 */
void bag_delete(bag_t *bag) {
	// check if bag is NULL
	if (bag == NULL) {
		return;
	}

	webpage_t *webpage = bag->head;
	while (webpage != NULL) {
		webpage_t *next = webpage->next;
		/*if (itemdelete != NULL) {
			// use func to delete each item
			itemdelete(record->item);
		}*/
		// free each webpage!
		free(webpage->url);
		free(webpage->html);
		free(webpage);
		webpage = next;
	}
	// free the bag too!
	free(bag);
}

void bag_delete_head(bag_t *bag) {
	if (bag == NULL) {
		return;
	}

	// delete head if they have the same url (always deleting the head??)
	webpage_t *next_head = bag->head->next;
	
	free(bag->head->url);
	free(bag->head->html);
	free(bag->head);
	
	bag->head = next_head;

}
