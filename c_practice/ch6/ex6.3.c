#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


struct key {
        char *word;
} keytab[] = {
         "a", "an", "and", "are", "at", "be", "by", "can", "did", "do", "done",
    "for", "from", "have", "he", "her", "his", "if", "in", "into", "is", "it",
    "its", "many", "must", "no", "none", "not", "of", "off", "on", "or",
    "our", "ours", "so", "such", "that", "the", "them", "they", "their",
    "this", "to", "too", "us", "was", "we", "were", "what", "who", "with",
    "without"

};



struct tnode {
	/* the tree node: */
	char *word;
	/* points to the text */
	/* number of occurrences */
	struct tnode *left;
	/* left child */
	struct tnode *right; /* right child */
	int lineno[100];
	int index;

};

#define maxword 100

#define nkeys (sizeof keytab / sizeof(keytab[0]))

char *keyword[nkeys];
int keycount[nkeys];

int biinsearch(char *word, struct key tab[], int n)
{
        int cond;
        int low, high, mid;
        low = 0;
        high = n - 1;
        while (low <= high) {
                mid = (low+high) / 2;
                if ((cond = strcmp(word, tab[mid].word)) < 0)
                        high = mid - 1;
                else if (cond > 0)
                        low = mid + 1;
                else
                        return mid;
        }
        return -1;
}




int lno = 1 ;

int getword(char *word, int lim)
{
        int c,d, getch(void);
        void ungetch(int);
        char *w = word;
	

        while (isspace(c = getch()) && c != '\n');

        if (c != EOF )
                *w++ = c;
	

        if (!isalpha(c)){
		
		if (c == '\n')
                	 lno++;

                if(c == '#'){
                         for(c=getch(); c != '\n' ;){
                                if(c == EOF)
                                        return EOF;
                                c=getch();
                        }
			
                }

                if(c == '\"'){
                        for(c=getch(); c != '\"' ;){
                                if(c == EOF)
                                        return EOF;
                                c=getch();
                        }
			
                }
                if(c == '/'){

                        if((c = getch()) == '/'){
                                for(c=getch(); c != '\n' ; ){
                                        if(c == EOF)
                                                return EOF;
                                        c=getch();
                                }
                        }


                        else if(c == '*'){
                        for(c=getch() , d = getch(); c != '*' || d != '/' ; c=getch(), d=getch()){
                                ungetch(d);
				
                        }
				
                        }
			lno++;
                 }
		
                *w = '\0';
                return c;
        }
	
        for ( ; --lim > 0; w++){
                
		if (!isalnum(*w = getch()) && *w != '_') {
			ungetch(*w);
                        break;
                }
        }

        *w = '\0';
        return word[0];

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


struct tnode *talloc(void)
{
        return (struct tnode *) malloc(sizeof(struct tnode));
}

struct treenode *addtree(struct tnode *p, char *w)
{
        int cond;
	static int i=0;
        if (p == NULL) {
                /* a new word has arrived */
                p = talloc();
                /* make a new node */
                p->word = sttrdup(w);
                p->left = p->right = NULL;
		p->lineno[p->index++] = lno;
        } 
	else if ((cond = strcmp(w, p->word)) == 0){
		if (p->lineno[p->index - 1] != lno)
	            p->lineno[p->index++] = lno;}
            
       
        else if (cond < 0)
                
                p->left = addtree(p->left, w );
        else
                
                p->right = addtree(p->right, w);
	
        return p;
}

void treeprint(struct tnode *p)
{
        if (p != NULL) {
                treeprint(p->left);
                printf("%s - " ,p->word);
		for(int j = 0 ; j < p->index ; j++)
			printf(" %d ", p->lineno[j]);
		printf("\n");
                treeprint(p->right);
        }
}

/* word frequency count */
int main()
{
	int n;	
	struct tnode *root;
	char word[maxword];
	root = NULL;
	while (getword(word, maxword) != EOF ){
		 if (isalpha(word[0])){

                 if ((n = biinsearch(word, keytab, nkeys)) == -1){
                                root = addtree(root, word );
                 }
		 }

                }

	
	treeprint(root);

	return 0;
}
#define bufsize 100
char buf[bufsize];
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
        if (bufp >= bufsize)
                printf("ungetch: too many characters\n");
        else
                buf[bufp++] = c;
}
  

