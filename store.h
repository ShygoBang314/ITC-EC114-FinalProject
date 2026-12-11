#ifndef STORE_H
#define STORE_H

#include <stdio.h>
#include <stdlib.h>

#define FNLENGTH 130
#define LOW(a) ((a<91 && a>64)?a+32:a)

typedef struct Node
{
    char* id;       /*L&D 1~15*/
    char* name;     /*L&D&S 1~31*/
    int quantity;   /*1~1000*/
    int unitCost;   /*1~10000*/
    int price;      /*1~10000, initialized with -1*/
    int batchId;    /*1~1000000*/
    struct Node* next;
} Product;

typedef struct Node2
{
    char* id;       /*L&D 1~15*/
    char* userId;   /*Registered user ID when cart is created under an active user, or NULL*/
    Product* item;
    struct Node2* next;
} Cart;

typedef struct Node3
{
    Product* ptr;
    struct Node3* next;
} Stock;

typedef struct Node4
{
    char* id;
    char* name;
    int price;
    struct Node4* next;
} Pin;

typedef struct UserNode
{
    char id[16];       /* up to 15 chars + '\0' */
    char password[16]; /* up to 15 chars + '\0' */
    int spent;         /* initialized with 0 */
    struct UserNode* next;
} User;

Product* IMPf(FILE* fp, Product* oPList, Pin** pindex, int* nextBatchId, int* importedCount);

int cmpf(char* a, char* b);

int ltf(char* a, char* b);

void copyStrf(char* dst, const char* src);

int isAlphaNumStrf(const char* s);

Product* findpf(Product* PL, char* tid);

Pin* findPinf(Pin* pinList, char* tid);

int PRIf(Pin* pinList, char* tid, int tprice);

Cart* CARf(Cart* oCart, char* cid, const char* activeUserId);

Product* ADDf(Product* oPLIST, char* tid, int quantity);

void pruneEmptyBatchesf(Product** PList);

int COUTf(Product** PList, Cart* CList, Pin* pindex,
          char* reqId, int threshold, char* promId, int discount,
          int* outTotal, int* outCost, int* outGiftCost, int* outProfit,
          char giftPids[][16], int giftCosts[], int* outGiftCount, int* outGiftShort,
          int* accRevenue, int* accCogs, int* accGiftCost, char* errPid);

void QUERf(Product* PList, Pin* pindex, char* tid);

void REPOf(Product* PList, Pin* pindex, int accRevenue, int accCogs, int accGiftCost);

int SAVEf(const char* filename, Product* PList, Pin* pindex,
          int nextBatchId, int hasPromo, char* reqId, int threshold, char* promId, int discount,
          int accRevenue, int accCogs, int accGiftCost);

int LOADf(const char* filename, Product** PList, Pin** pindex, Cart** ctList,
          int* nextBatchId, int* hasPromo, char* reqId, int* threshold, char* promId, int* discount,
          int* accRevenue, int* accCogs, int* accGiftCost);

void corgiAttackf(Product** PList, Pin* pindex);

User* findUserf(User* uList, const char* uid);

int addUserf(User** uList, const char* uid, const char* pwd, User** currentUser);

const char* getCustomerLevelStrf(int total);

const char* getCustomerTitleStrf(int total);

void handleUserCmdLinef(const char* args, User** uList, User** currentUser);

void recordUserSpendf(User* uList, const char* userId, int amount);

void freeUserLinkf(User* h);

Stock* cfstockf(Product* PList, char* tid, int tamount);

void cstotalf(Product* PDList, int price, int discount);

void freeLinkf(Product* h);

void freePinLinkf(Pin* h);

void freeCartLinkf(Cart* h);

#endif
