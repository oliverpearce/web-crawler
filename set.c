#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// given code! :D
typedef struct Record Record;
struct Record {
	char *name; // name of node
	void *item; // value of node
	Record *next; // pointer to next node
};

/* newitem: create new item from name and value */
Record *newitem(char *name, void *item)
{
	Record *newp;

	newp = (Record *) malloc(sizeof(Record));
	newp->name = name;
	newp->item = item;
	newp->next = NULL;
	return newp;
}

/* addfront: add newp to front of listp */
Record *addfront(Record *listp, Record *newp)
{
	newp->next = listp;
	return newp;
}

/* lookup: sequential search for name in listp */
Record *lookup(Record *listp, char *name)
{
	for ( ; listp != NULL; listp = listp->next) {
		//printf("%s in set\n", listp->name);
		if (strcmp(name, listp->name) == 0)
			return listp;
	}
	return NULL;	/* no match */
}

// my own code
typedef struct set_t {
	Record *head;
} set_t;

/* Create a new (empty) set; return NULL if error. */
set_t* set_new(void) {
	set_t *new_set = (set_t *) malloc(sizeof(set_t));

	// return NULL if error
	if (new_set == NULL) {
		return NULL;
	} 

	new_set->head = NULL;
	return new_set;
}

/* Insert item, identified by a key (string), into the given set.
 * The key string is copied for use by the set.
 * Return false if key exists, any parameter is NULL, or error;
 * return true iff new item was inserted.
 */
bool set_insert(set_t *set, const char *key, void *item) {
	// check null
	if (set == NULL || key == NULL) {
		return false;
	}
	
	// check if key exists
	Record *has_record = lookup(set->head, (char *)key);
	if (has_record != NULL) {
		return false;
	}

	char* new_key = strdup(key);

	// create a new record
	Record *new_record = newitem((char *)new_key, (void *)item);
	
	// check if error
	if (new_record == NULL) {
		return false;
	}
 	//printf("SET inserting %s\n", key);	
	// return true iff new item was inserted
	set->head = addfront(set->head, new_record);
	//printf("THE NAME OF HEAD IN SET IS %s\n", set->head->name);
	return true;
}

/* Return the item associated with the given key;
 * return NULL if set is NULL, key is NULL, or key is not found.
 */
void *set_find(set_t *set, const char *key) {
	// check if set or key is NULL
	if (set == NULL || key == NULL) {
		return NULL;
	}
	
	// loopkup returns value at key
	Record *target = lookup(set->head, (char*)key);
	
	// check if key is not found
	if (target == NULL) {
		return NULL;
	} 
	return (target->item);
}

/* Print the whole set; provide the output file and func to print each item.
 * Ignore if NULL fp. Print (null) if NULL set.
 * Print a set with no items if NULL itemprint.
*/
void set_print(set_t *set, FILE *fp,
               void (*itemprint)(FILE *fp, const char *key, void *item) ) {
	// print (null) to file if NULL set
	if (set == NULL) {
		fprintf(fp, "(null)\n");
	}

	// print ONLY KEYS if NULL itemprint
	if (itemprint == NULL) {
		Record *record = set->head;
		while (record != NULL) {	
			fprintf(fp, "%p\n", record->item);
			record = record->next;
		}
	}

	// print the whole set to output file
	Record *record = set->head;
	while (record != NULL) {
		// use itemprint to print each node
		itemprint(fp, record->name, (record->item));
		record = record->next;
	}
}

/* Iterate over all items in the set, in undefined order.
 * Call the given function on each item, with (arg, key, item).
 * If set==NULL or itemfunc==NULL, do nothing.
 */
void set_iterate(set_t *set, void *arg,
                 void (*itemfunc)(void *arg, const char *key, void *item) ){
	// check if set or itemfunc is NULL
	if (set == NULL || itemfunc == NULL) {
		return;
	}

	// call the given function on each item
	Record *record = set->head;
	while (record != NULL) {
		itemfunc(arg, record->name, record->item);
		record = record->next;
	}
}

/* Delete the whole set; ignore NULL set.
 * Provide a function that will delete each item (may be NULL).
 */
void set_delete(set_t *set, void (*itemdelete)(void *item) ) {
	// check if set is NULL
	if (set == NULL) {
		return;
	}

	Record *record = set->head;
	while (record != NULL) {
		Record *next = record->next;
		if (itemdelete != NULL) {
			// use func to delete each item
			itemdelete(record->item);
		}
		// free each record!
		free(record->name);
		free(record);
		record = next;
	}
	// free the set too!
	free(set);
}
