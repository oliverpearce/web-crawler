#ifndef BAG_H_
#define BAG_H_
#include <stdbool.h>
#include <stdio.h>
 
typedef struct webpage_t webpage_t;
struct webpage_t {
        char *url;
        char *html;
        size_t length;
        int depth;
        webpage_t *next;
};


typedef struct bag_t bag_t;
struct bag_t {
	webpage_t* head;
};

/* Create a new (empty) bag; return NULL if error. */
bag_t* bag_new(void);

/* Insert item, identified by a key (string), into the given bag.
 * The key string is copied for use by the bag.
 * Return false if key exists, any parameter is NULL, or error;
 * return true iff new item was inserted.
 */
bool bag_insert(bag_t *bag, webpage_t *webpage);

/* Return the item associated with the given key;
 * return NULL if bag is NULL, key is NULL, or key is not found.
 */
webpage_t *bag_find(bag_t *bag, char *url);

/* Print the whole bag; provide the output file and func to print each item.
 * Ignore if NULL fp. Print (null) if NULL bag.
 * Print a bag with no items if NULL itemprint.
*/
void bag_print(bag_t *bag, FILE *fp,
               void (*itemprint)(FILE *fp, const char *key, void *item) );

/* Iterate over all items in the bag, in undefined order.
 * Call the given function on each item, with (arg, key, item).
 * If bag==NULL or itemfunc==NULL, do nothing.
 */
void bag_iterate(bag_t *bag, void *arg,
                 void (*itemfunc)(void *arg, const char *key, void *item) );

/* Delete the whole bag; ignore NULL bag.
 * Provide a function that will delete each item (may be NULL).
 */
void bag_delete(bag_t *bag );

void bag_delete_head(bag_t *bag);

#endif // BAG_H_
