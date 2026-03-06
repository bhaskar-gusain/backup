#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


#define MAXWORD 100

int get_name = 0;
int get_def = 0;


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

char *sttrdup(char *s)
{
        char *p;
        /* make a duplicate of s */
        p = (char *) malloc(strlen(s)+1); /* +1 for '\0' */
        if (p != NULL)
                strcpy(p, s);
        return p;
}



int getword(char *word, int lim)
{
     
	int c,d, getch(void);
        void ungetch(int);
        char *w = word;

        while (isspace(c = getch()));

        if (c != EOF)
                *w++ = c;

        if (!isalnum(c) && get_name == 0 && get_def == 0) {

                if(c == '#'){
			
			if((c=getch()) == ' '){
				return c;
			}
			ungetch(c);
			
			while (isalnum(c=getch()))
                        	*w++ = c;

			if(c == '\n'){
	
				return 0;
			}
			if(c == ' '){
				while((c=getch()) == ' ');
				if(c == '\n')
					return 0;
				}
			
			ungetch(c);
			
			*w = '\0';
			return word[0];

		}
		return c;
        }

	if(get_name == 1){
		
                while (isalnum(c=getch()))
                        *w++ = c; 
		
		if(c == '\n'){
			return 0;
		}
		if(c == ' '){
		    while((c=getch()) == ' ');
		    if(c == '\n'){
			    get_name=0;
			    return 0;
		    }
		} 
		
		ungetch(c);

        *w = '\0';
        return word[0];


	}
	if(get_def == 1 && get_name == 0){

		while (isalnum(c=getch()))
			*w++ = c;

        *w = '\0';
        return word[0];


        }

}


int main()
{	
	char word[MAXWORD];
	char result[MAXWORD];	
	char result2[MAXWORD];
	int i,c;
	
	while ((c = getword(word, MAXWORD)) != EOF){
		if(word[0] == '#' && c != 0){
			if(strcmp(word,"#define") == 0)
				get_name = 1;
			else
				get_name = 0;
		}

		else if(get_name == 1)
		{
			strcpy(result,word);
			get_name = 0;
			get_def = 1;

		}
		else if(get_def == 1)
                {
                     	strcpy(result2,word);
			get_def=0;
			install(result,result2);
			
                }

	}

	printf("\n");
	for (i = 0; i < HASHSIZE; i++)
		if (hashtab[i] != NULL) {
			struct nlist *np;
			for (np = hashtab[i]; np != NULL; np = np->next)
				printf("%s - %s\n", np->name, np->defn);
		}

	return 0;
}


#define BUFSIZE 100
char buf[BUFSIZE];
int bufp = 0;
/* buffer for ungetch */
/* next free position in buf */
int getch(void) /* get a (possibly pushed-back) character */
{
        return (bufp > 0) ? buf[--bufp] : getchar();
}
void ungetch(int c)
/* push character back on input */
{
        if (bufp >= BUFSIZE)
                printf("ungetch: too many characters\n");
        else
                buf[bufp++] = c;
}
  
