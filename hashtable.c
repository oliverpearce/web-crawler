#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "set.h"
#include "hashtable.h"

typedef struct hashtable_t {
	set_t **table;
	int table_size;
} hashtable_t;

/* Create a new (empty) hashtable; return NULL if error. */
hashtable_t *hashtable_new(const int num_slots){
	hashtable_t *ht = (hashtable_t *) malloc(sizeof(hashtable_t));

    	// return NULL if error
	if (ht == NULL) {
        	return NULL;
    	}

	// set table to a list of sets
	ht->table = malloc(num_slots * sizeof(set_t*));
    	if (ht->table == NULL) {
        	free(ht);
        	return NULL;
    	}

	ht->table_size = num_slots;

	// initialize table with empty sets.
	for (int i = 0; i < num_slots; i++) {
		ht->table[i] = set_new();
	}

	return ht;
}

// epic hash function!!!! 
int hash(hashtable_t *ht, const char *key) {
	int hash_val = 5151;
	int c;

	// iterate through every character in key
	while ((c = *key++) != 0) {
		hash_val += c * 2;
	}

	hash_val %= ht->table_size;

	return hash_val;
}

/* Insert item, identified by key (string), into the given hashtable.
 * The key string is copied for use by the hashtable.
 * Return false if key exists in ht, any parameter is NULL, or error;
 * return true iff new item was inserted.
 */
bool hashtable_insert(hashtable_t *ht, const char *key, void *item) {
	// check if params are null
	if (ht == NULL || key == NULL) {
		return false;
	}
	
	// copy the key for the ht (i dont think a literal copy oops) 
        // char *key_copy = strdup(key);

	// get a hash value!
	int hash_value = hash(ht, key);
	//printf("hash value is %d\n", hash_value);

	//printf("inserting %s into the hashtable!\n", key);	
	// set insert takes care of all the NULL and errors
	return set_insert(ht->table[hash_value], key, item);
}

/* Return the item associated with the given key;
 * return NULL if hashtable is NULL, key is NULL, key is not found.
 */
void *hashtable_find(hashtable_t *ht, const char *key) {
	// check if hashtable or key is NULL
	if (ht == NULL || key == NULL) {
		return NULL;
	}

	// check if key is found, otherwise return NULL
	int hash_value = hash(ht, (char*)key);

	// printf("hash_value for %s is %d\n", key, hash_value);
    	if (ht->table[hash_value] != NULL) {
		return set_find(ht->table[hash_value], key);
    	}

	return NULL;
}

/* Print the whole table; provide the output file and func to print each item.
 * Ignore if NULL fp. Print (null) if NULL ht.
 * Print a table with no items if NULL itemprint.
 */
void hashtable_print(hashtable_t *ht, FILE *fp,
                     void (*itemprint)(FILE *fp, const char *key, void *item)) {
	// print (null) to file if NULL set
	if (ht == NULL) {
		fprintf(fp, "(null)\n");
	}

	// print ONLY KEYS if NULL itemprint
	if (itemprint == NULL) {
		for (int i = 0; i < ht->table_size; i++) {
			if (ht->table[i] != NULL) {
				fprintf(fp, "%p\n", (void *)ht->table[i]);
			}
		}	
	}

	// print the hashtable to output file with given function
	for (int i = 0; i < ht->table_size; i++) {
		if (ht->table[i] != NULL) {
			// use itemprint to print each node
			set_print(ht->table[i], fp, itemprint);
		//itemprint(fp, ht->table[i]->head->key, ht->table[i]->head->item);
		}
	}
}

/* Iterate over all items in the table; in undefined order.
 * Call the given function on each item, with (arg, key, item).
 * If ht==NULL or itemfunc==NULL, do nothing.
 */
void hashtable_iterate(hashtable_t *ht, void *arg,
               void (*itemfunc)(void *arg, const char *key, void *item) ){
	// check if ht or itemfunc is NULL
	if (ht == NULL || itemfunc == NULL) {
		return;
	}

	for (int i = 0; i < ht->table_size; i++) {
		if (ht->table[i] != NULL) {
			set_iterate(ht->table[i], arg, itemfunc);
			//itemfunc(arg, ht->table[i]->head->key, ht->table[i]->head->item);
		}
	}
}

/* Delete the whole hashtable; ignore NULL ht.
 * Provide a function that will delete each item (may be NULL).
 */
void hashtable_delete(hashtable_t *ht, void (*itemdelete)(void *item) ) {
	// check if ht is NULL
	if (ht == NULL) {
		return;
	}

	for (int i = 0; i < ht->table_size; i++) {
		if (ht->table[i] != NULL) {
			set_delete(ht->table[i], itemdelete);
		}
	}

	free(ht->table);
	free(ht);
}
