#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


struct tnode {
	/* the tree node: */
	char *word;
	/* points to the text */
	int count;
	/* number of occurrences */
	struct tnode *left;
	/* left child */
	struct tnode *right; /* right child */
};

#define MAXWORD 100



int getword(char *word, int lim)
{
        int c,d, getch(void);
        void ungetch(int);
        char *w = word;

        while (isspace(c = getch()));

        if (c != EOF)
                *w++ = c;

        if (!isalpha(c)) {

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
        if (p == NULL) {
                /* a new word has arrived */
                p = talloc();
                /* make a new node */
                p->word = sttrdup(w);
                p->count = 1;
                p->left = p->right = NULL;
        } else if ((cond = strcmp(w, p->word)) == 0)
                p->count++;
        /* repeated word */
        else if (cond < 0)
                /* less than into left subtree */
                p->left = addtree(p->left, w);
        else
                /* greater than into right subtree */
                p->right = addtree(p->right, w);
        return p;
}
int cnt = 0 ;
void treeprint(struct tnode *p)
{
	if (p != NULL) {
             
			treeprint(p->left);
			if(p->count == cnt)
                		printf("%4d %s\n", p->count, p->word);
                	treeprint(p->right);
		}
        

}

void sort(struct tnode *p)
{
	if(p != NULL){	
	
		sort(p->left);
		if(p->count > cnt)
		{
			cnt = p->count;

		}
		sort(p->right);

	}	

}


int main()
{	
	struct tnode *root;
	char word[MAXWORD];
	root = NULL;
	while (getword(word, MAXWORD) != EOF)
		if (isalpha(word[0]))
			root = addtree(root, word);
	
	sort(root);
	for( ; cnt>0 ; cnt--){
		treeprint(root);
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
  

