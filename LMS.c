#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 100
#define MAX_USERS 50
#define ALPHABET 26
#define TABLE_SIZE 50
#define MAX_EVENTS 100

typedef struct{
    int id;
    char title[50];
    char author[50];
}Book;

Book library[MAX_BOOKS];
int bookCount=0;

/* =========================
   PRIYANSH
   Book Catalog (Sorted Array)
   ========================= */

void addBook(){
    Book b;
    printf("Book ID: ");
    scanf("%d",&b.id);

    printf("Title: ");
    scanf(" %[^\n]",b.title);

    printf("Author: ");
    scanf(" %[^\n]",b.author);

    int i=bookCount-1;
    while(i>=0 && library[i].id>b.id){
        library[i+1]=library[i];
        i--;
    }
    library[i+1]=b;
    bookCount++;
}

void searchBook(){
    int id;
    printf("Enter ID: ");
    scanf("%d",&id);

    int l=0,r=bookCount-1;
    while(l<=r){
        int m=(l+r)/2;

        if(library[m].id==id){
            printf("%d | %s | %s\n",
            library[m].id,
            library[m].title,
            library[m].author);
            return;
        }

        if(library[m].id<id) l=m+1;
        else r=m-1;
    }

    printf("Book not found\n");
}

/* =========================
   DISHAN
   Trie for title prefix
   ========================= */

typedef struct Trie{
    int end;
    struct Trie* child[ALPHABET];
}Trie;

Trie* root=NULL;

Trie* newNode(){
    Trie* n=malloc(sizeof(Trie));
    n->end=0;
    for(int i=0;i<ALPHABET;i++) n->child[i]=NULL;
    return n;
}

void insertTitle(char *word){
    Trie* cur=root;

    for(int i=0;word[i];i++){
        if(!isalpha(word[i])) continue;

        int idx=tolower(word[i])-'a';

        if(!cur->child[idx])
            cur->child[idx]=newNode();

        cur=cur->child[idx];
    }

    cur->end=1;
}

void dfs(Trie* node,char *buf,int depth){
    if(node->end){
        buf[depth]='\0';
        printf("%s\n",buf);
    }

    for(int i=0;i<ALPHABET;i++){
        if(node->child[i]){
            buf[depth]='a'+i;
            dfs(node->child[i],buf,depth+1);
        }
    }
}

void autocomplete(){
    char prefix[50];
    printf("Prefix: ");
    scanf("%s",prefix);

    Trie* cur=root;

    for(int i=0;prefix[i];i++){
        int idx=tolower(prefix[i])-'a';

        if(!cur->child[idx]){
            printf("No match\n");
            return;
        }

        cur=cur->child[idx];
    }

    char buf[50];
    strcpy(buf,prefix);
    dfs(cur,buf,strlen(prefix));
}

/* =========================
   JAYSEN
   Inverted Index (keyword search)
   ========================= */

typedef struct Node{
    int id;
    struct Node* next;
}Node;

Node* indexTable[TABLE_SIZE];

int hash(char *s){
    int h=0;
    for(int i=0;s[i];i++)
        h=(h*31+s[i])%TABLE_SIZE;
    return h;
}

void addKeyword(char *word,int id){
    int h=hash(word);

    Node* n=malloc(sizeof(Node));
    n->id=id;
    n->next=indexTable[h];

    indexTable[h]=n;
}

void searchKeyword(){
    char word[50];

    printf("Keyword: ");
    scanf("%s",word);

    int h=hash(word);

    Node* cur=indexTable[h];

    while(cur){
        printf("Book ID: %d\n",cur->id);
        cur=cur->next;
    }
}

/* =========================
   SHIV
   User Management (Hash Table)
   ========================= */

typedef struct User{
    int id;
    char name[50];
    struct User* next;
}User;

User* users[TABLE_SIZE];

void addUser(){
    User* u=malloc(sizeof(User));

    printf("User ID: ");
    scanf("%d",&u->id);

    printf("Name: ");
    scanf(" %[^\n]",u->name);

    int h=u->id%TABLE_SIZE;

    u->next=users[h];
    users[h]=u;
}

void findUser(){
    int id;

    printf("Enter user id: ");
    scanf("%d",&id);

    int h=id%TABLE_SIZE;

    User* cur=users[h];

    while(cur){
        if(cur->id==id){
            printf("%d | %s\n",cur->id,cur->name);
            return;
        }
        cur=cur->next;
    }

    printf("User not found\n");
}

/* =========================
   ANUSHKA
   Entry Exit Tracking (Deque)
   ========================= */

typedef struct{
    int user;
    char type[10];
}Event;

Event logEvents[MAX_EVENTS];
int front=0,rear=0,size=0;

void recordEvent(){
    int id;
    char type[10];

    printf("User ID: ");
    scanf("%d",&id);

    printf("Entry/Exit: ");
    scanf("%s",type);

    logEvents[rear].user=id;
    strcpy(logEvents[rear].type,type);

    rear=(rear+1)%MAX_EVENTS;

    if(size<MAX_EVENTS) size++;
}

void showEvents(){
    int i=front;

    for(int c=0;c<size;c++){
        printf("User %d %s\n",
        logEvents[i].user,
        logEvents[i].type);

        i=(i+1)%MAX_EVENTS;
    }
}

/* =========================
   MAIN
   ========================= */

int main(){

    root=newNode();

    int choice;

    while(1){

        printf("\n1 Add Book\n");
        printf("2 Search Book\n");
        printf("3 Autocomplete Title\n");
        printf("4 Keyword Search\n");
        printf("5 Add User\n");
        printf("6 Find User\n");
        printf("7 Record Entry/Exit\n");
        printf("8 Show Logs\n");
        printf("0 Exit\n");

        printf("Choice: ");
        scanf("%d",&choice);

        if(choice==1){
            addBook();
            insertTitle(library[bookCount-1].title);
            addKeyword(library[bookCount-1].title,
                       library[bookCount-1].id);
        }

        else if(choice==2) searchBook();
        else if(choice==3) autocomplete();
        else if(choice==4) searchKeyword();
        else if(choice==5) addUser();
        else if(choice==6) findUser();
        else if(choice==7) recordEvent();
        else if(choice==8) showEvents();
        else if(choice==0) break;
    }

    return 0;
}