#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

struct nlist {
	/* table entry: */
	struct nlist *next;
	/* next entry in chain */
	char *name;
	/* defined name */
	char *defn;
	/* replacement text */
};


#define HASHSIZE 101
static struct nlist *hashtab[HASHSIZE];

unsigned hash(char *s)
{
	unsigned hashval;
	for (hashval = 0; *s != '\0'; s++)
		hashval = *s + 31 * hashval;
	return hashval % HASHSIZE;
}

struct nlist *lookup(char *s)
{
	struct nlist *np;
	for (np = hashtab[hash(s)]; np != NULL; np = np->next)
		if (strcmp(s, np->name) == 0)
			return np;
	/* found */
	return NULL;
	/* not found */
}


struct nlist *lookup(char *);
char *sttrdup(char *);
/* install: put (name, defn) in hashtab */
struct nlist *install(char *name, char *defn)
{
	struct nlist *np;
	unsigned hashval;
	if ((np = lookup(name)) == NULL) { /* not found */
		np = (struct nlist *) malloc(sizeof(*np));
		if (np == NULL || (np->name = sttrdup(name)) == NULL)
			return NULL;
		hashval = hash(name);
		np->next = hashtab[hashval];
		hashtab[hashval] = np;
	} else
		/* already there */
		free((void *) np->defn);
	/*free previous defn */
	if ((np->defn = sttrdup(defn)) == NULL)
		return NULL;
	return np;
}
/*
void uninstall(char *name)
{
        struct nlist *np;
	unsigned hashval;

        if ((np = lookup(name)) != NULL) { 
                free((void *) np->name);
		free((void *) np->defn);
		//free(np);
	}
        return;
}
*/

void undef(char *s) {
    struct nlist *currentPtr, *previousPtr;

    for (previousPtr = NULL, currentPtr = hashtab[hash(s)];
            currentPtr != NULL;
            previousPtr = currentPtr, currentPtr = currentPtr->next) {

        if (strcmp(currentPtr->name, s) == 0) {
            if (previousPtr == NULL) /* first element */
                hashtab[hash(s)] = currentPtr->next;
            else /* element in the middle or at the end */
                previousPtr->next = currentPtr->next;
            /* free memory */
            free(currentPtr->name);
            free(currentPtr->defn);
            free(currentPtr);
            return;
        }
    }
}

char *sttrdup(char *s)
{
        char *p;
        /* make a duplicate of s */
        p = (char *) malloc(strlen(s)+1); /* +1 for '\0' */
        if (p != NULL)
                strcpy(p, s);
        return p;
}

int main()
{
    
    struct nlist *entry = lookup("b");
    entry = install("b","10");
    undef("b");
    if (entry != NULL) {
        printf("Found: %s -> %s\n", entry->name, entry->defn);

    } else {
        printf("Not found.\n");
    }
    return 0;
}

