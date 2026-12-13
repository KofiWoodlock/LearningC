/* Program that counts the number of keywords in a given C program */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAXWORD 100
#define NUMKEYS (sizeof(map) / sizeof(keyword))

int getword(char *word, int lim);
int binarysearch(char *word, keyword m[], int n);
int getch(void);
void ungetch(int c);

typedef struct {
    char *word;
    int count;
} keyword;

/* note: this list does not contain every keyword in C 
since it is an illustrative example */
keyword map[] = {
    "auto", 0,
    "break", 0,
    "case", 0,
    "char", 0,
    "const", 0,
    "continue", 0,
    "default", 0,
    "unsigned", 0,
    "void", 0,
    "while", 0
};


int main(int argc, char const *argv[])
{
    int n;
    char word[MAXWORD];
    
    while (getword(word, MAXWORD) != EOF)
        if (isalpha(word[0])) {
            if ((n = binarysearch(word, map, NUMKEYS)) >= 0) {
                map[n].count++;
            }
        }
    for (n = 0; n < NUMKEYS; n++) {
        if (map[n].count > 0) {
            printf("%4d occurences of %s\n", map[n].count, map[n].word);
        }
    }
    
    return 0;
}

/* Performs binary search to match a potential keyword in keyword map */
int binarysearch(char *word, keyword m[], int n) {
    int wordcmp;
    int low, high, mid;
    
    low = 0;
    high = n-1;
    while (low <= high) {
        mid = (low + high) / 2;
        if ((wordcmp = strcmp(word, m[mid].word)) < 0)
            high = mid - 1;
        else if (wordcmp > 0)
            low = mid + 1;
        else
            return mid;
    }
    return -1;
}

/*______9hello */

/* Gets next word or character from input */
int getword(char *word, int lim) {
    int c;
    char *wp = word;
    while (isspace(c = getch()))
        ;
    if (c != EOF)
        *wp++ = c;
    if (!isalpha(c)) {
        *wp = '\0';
        return c;
    }
    for ( ; --lim > 0; wp++) {
        if (!isalnum(*wp = getch())) {
            ungetch(*wp);
            break;
        }
    }
    *wp = '\0';
    return word[0];
}

int getch() {
    return
}