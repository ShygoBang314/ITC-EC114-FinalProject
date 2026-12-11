#include "store.h"

Product* IMPf(FILE* fp, Product* oPList, Pin** pindex, int* nextBatchId, int* importedCount)
{
    Product* pp, *nwe, *ppp;
    Pin* inp;
    int c;
    char* p;

    pp = oPList;
    ppp = oPList;
    while (pp != NULL && pp->next != NULL) pp = pp->next;
    *importedCount = 0;

    for (;;)
    {
        c = fgetc(fp);
        while (c == '\n' || c == '\r') c = fgetc(fp);
        if (c == EOF) break;

        nwe = (Product*)malloc(sizeof(Product));
        nwe->id = (char*)malloc(16*sizeof(char));
        nwe->name = (char*)malloc(32*sizeof(char));
        nwe->price = -1;
        nwe->batchId = (*nextBatchId)++;
        nwe->next = NULL;

        p = nwe->id;
        *p++ = (char)c;
        while ((c = fgetc(fp)) != '#' && c != EOF)
            *p++ = (char)c;
        *p = '\0';
        fgetc(fp);
        fgetc(fp);

        p = nwe->name;
        while ((c = fgetc(fp)) != '@' && c != EOF)
            *p++ = (char)c;
        *p = '\0';
        fgetc(fp);
        fgetc(fp);

        fscanf(fp, "%d", &(nwe->quantity));
        fgetc(fp);
        fgetc(fp);
        fgetc(fp);
        fscanf(fp, "%d", &(nwe->unitCost));

        inp = findPinf(*pindex, nwe->id);
        if (inp == NULL)
        {
            inp = (Pin*)malloc(sizeof(Pin));
            inp->id = (char*)malloc(16*sizeof(char));
            inp->name = (char*)malloc(32*sizeof(char));
            copyStrf(inp->id, nwe->id);
            copyStrf(inp->name, nwe->name);
            inp->price = -1;
            inp->next = *pindex;
            *pindex = inp;
        }

        if (pp == NULL)
        {
            pp = nwe;
            ppp = pp;
        }
        else
        {
            pp->next = nwe;
            pp = pp->next;
        }
        (*importedCount)++;
    }
    return ppp;
}

int cmpf(char* a, char* b)
{
    int i;
    if (a == NULL || b == NULL) return 0;
    for (i = 0; (*(a+i) == *(b+i)) && (*(a+i) != '\0'); ++i);
    if ((*(a+i) == '\0') && (*(a+i) == *(b+i)))
        return 1;
    else
        return 0;
}

int ltf(char* a, char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if ((unsigned char)a[i] < (unsigned char)b[i]) return 1;
        if ((unsigned char)a[i] > (unsigned char)b[i]) return 0;
        ++i;
    }
    return (a[i] == '\0' && b[i] != '\0') ? 1 : 0;
}

void copyStrf(char* dst, const char* src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

int isAlphaNumStrf(const char* s)
{
    int i = 0;
    if (s == NULL || s[0] == '\0') return 0;
    while (s[i] != '\0')
    {
        unsigned char ch = (unsigned char)s[i];
        int is_alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int is_digit = (ch >= '0' && ch <= '9');
        if (!is_alpha && !is_digit) return 0;
        ++i;
    }
    return (i <= 15) ? 1 : 0;
}

Product* findpf(Product* PL, char* tid)
{
    Product* p;
    for (p = PL; (p != NULL) && (cmpf(p->id, tid) == 0); p = p->next);
    return p;
}

Pin* findPinf(Pin* pinList, char* tid)
{
    Pin* p;
    for (p = pinList; (p != NULL) && (cmpf(p->id, tid) == 0); p = p->next);
    return p;
}

int PRIf(Pin* pinList, char* tid, int tprice)
{
    Pin* tinp = findPinf(pinList, tid);
    if (tinp != NULL)
    {
        tinp->price = tprice;
        return 0;
    }
    else
        return 1;
}

Cart* CARf(Cart* oCart, char* cid, const char* activeUserId)
{
    Cart* nwe;
    nwe = (Cart*)malloc(sizeof(Cart));
    nwe->next = oCart;
    nwe->id = cid;
    nwe->item = NULL;
    if (activeUserId != NULL && activeUserId[0] != '\0')
    {
        nwe->userId = (char*)malloc(16*sizeof(char));
        copyStrf(nwe->userId, activeUserId);
    }
    else
    {
        nwe->userId = NULL;
    }
    return nwe;
}

Product* ADDf(Product* oPLIST, char* tid, int quantity)
{
    Product* pp, *nwe;
    for (pp = oPLIST; (pp != NULL) && (cmpf(pp->id, tid) == 0); pp = pp->next);
    if (pp != NULL)
    {
        pp->quantity = pp->quantity + quantity;
        free(tid);
        return oPLIST;
    }
    else
    {
        nwe = (Product*)malloc(sizeof(Product));
        nwe->next = oPLIST;
        nwe->id = tid;
        nwe->name = NULL;
        nwe->quantity = quantity;
        nwe->unitCost = 0;
        nwe->price = -1;
        nwe->batchId = 0;
        return nwe;
    }
}

void pruneEmptyBatchesf(Product** PList)
{
    Product *cur = *PList, *prev = NULL;
    while (cur != NULL)
    {
        if (cur->quantity <= 0)
        {
            Product *to_free = cur;
            if (prev == NULL)
                *PList = cur->next;
            else
                prev->next = cur->next;
            cur = cur->next;
            free(to_free->id);
            free(to_free->name);
            free(to_free);
        }
        else
        {
            prev = cur;
            cur = cur->next;
        }
    }
}

int COUTf(Product** PList, Cart* CList, Pin* pindex,
          char* reqId, int threshold, char* promId, int discount,
          int* outTotal, int* outCost, int* outGiftCost, int* outProfit,
          char giftPids[][16], int giftCosts[], int* outGiftCount, int* outGiftShort,
          int* accRevenue, int* accCogs, int* accGiftCost, char* errPid)
{
    /*
    1-no cart
    2-no product
    3-no stock
    4-no price
    */
    Product *cp, *p;
    Pin *pinp;
    int total = 0, cost = 0, gift_cost = 0, req_qty = 0;

    if (CList == NULL) return 1;

    Product *sorted = NULL;
    for (cp = CList->item; cp != NULL; cp = cp->next)
    {
        Product *sn = (Product*)malloc(sizeof(Product));
        *sn = *cp;
        sn->next = NULL;
        if (sorted == NULL || ltf(sn->id, sorted->id))
        {
            sn->next = sorted;
            sorted = sn;
        }
        else
        {
            Product *cur = sorted;
            while (cur->next != NULL && !ltf(sn->id, cur->next->id))
                cur = cur->next;
            sn->next = cur->next;
            cur->next = sn;
        }
    }

    /* Step 1: Check price first, then stock, in ascending product ID order */
    for (cp = sorted; cp != NULL; cp = cp->next)
    {
        int avail = 0;
        pinp = findPinf(pindex, cp->id);
        if (pinp == NULL)
        {
            while (sorted != NULL) { Product *t = sorted->next; free(sorted); sorted = t; }
            return 2;
        }
        if (pinp->price == -1)
        {
            while (sorted != NULL) { Product *t = sorted->next; free(sorted); sorted = t; }
            return 4;
        }

        for (p = *PList; p != NULL; p = p->next)
        {
            if (cmpf(p->id, cp->id) && p->quantity > 0)
                avail += p->quantity;
        }
        if (avail < cp->quantity)
        {
            copyStrf(errPid, cp->id);
            while (sorted != NULL) { Product *t = sorted->next; free(sorted); sorted = t; }
            return 3;
        }
    }

    /* Step 2: Price calculation */
    for (cp = CList->item; cp != NULL; cp = cp->next)
    {
        if (discount > 0 && cmpf(cp->id, reqId))
            req_qty += cp->quantity;
    }

    for (cp = sorted; cp != NULL; cp = cp->next)
    {
        int unit_price = 0, p_pct = 100, subtotal;
        pinp = findPinf(pindex, cp->id);
        unit_price = pinp->price;
        if (discount > 0 && cmpf(cp->id, promId) && req_qty >= threshold)
            p_pct = discount;
        subtotal = (unit_price * cp->quantity * p_pct + 50) / 100;
        total += subtotal;
    }

    /* Step 3: Take stock (FIFO) and compute COST */
    for (cp = sorted; cp != NULL; cp = cp->next)
    {
        int need = cp->quantity;
        for (p = *PList; p != NULL && need > 0; p = p->next)
        {
            if (cmpf(p->id, cp->id) && p->quantity > 0)
            {
                int take = (p->quantity < need) ? p->quantity : need;
                p->quantity -= take;
                need -= take;
                cost += take * p->unitCost;
            }
        }
    }
    pruneEmptyBatchesf(PList);

    while (sorted != NULL) { Product *t = sorted->next; free(sorted); sorted = t; }

    /* Step 4: Gifts (1 per full 1000 of TOTAL) */
    int gifts_due = total / 1000;
    int given = 0;
    int g;
    for (g = 0; g < gifts_due; ++g)
    {
        int best_found = 0;
        long long best_metric = 0;
        char best_id[16];
        Product *best_batch = NULL;

        for (pinp = pindex; pinp != NULL; pinp = pinp->next)
        {
            Product *oldest_batch = NULL;
            if (pinp->price == -1) continue;

            for (p = *PList; p != NULL; p = p->next)
            {
                if (cmpf(p->id, pinp->id) && p->quantity > 0)
                {
                    oldest_batch = p;
                    break;
                }
            }
            if (oldest_batch == NULL) continue;

            long long metric = (long long)pinp->price - (long long)oldest_batch->unitCost;
            if (!best_found ||
                metric < best_metric ||
                (metric == best_metric && ltf(pinp->id, best_id)))
            {
                copyStrf(best_id, pinp->id);
                best_metric = metric;
                best_batch = oldest_batch;
                best_found = 1;
            }
        }

        if (!best_found || best_batch == NULL) break;

        best_batch->quantity -= 1;
        gift_cost += best_batch->unitCost;
        copyStrf(giftPids[given], best_id);
        giftCosts[given] = best_batch->unitCost;
        ++given;
        pruneEmptyBatchesf(PList);
    }

    *outTotal = total;
    *outCost = cost;
    *outGiftCost = gift_cost;
    *outProfit = total - cost - gift_cost;
    *outGiftCount = given;
    *outGiftShort = gifts_due - given;

    *accRevenue += total;
    *accCogs += cost;
    *accGiftCost += gift_cost;

    return 0;
}

void QUERf(Product* PList, Pin* pindex, char* tid)
{
    Pin* pinp = findPinf(pindex, tid);
    Product* p;
    int stock = 0;

    if (pinp == NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }

    for (p = PList; p != NULL; p = p->next)
    {
        if (cmpf(p->id, tid) && p->quantity > 0)
            stock += p->quantity;
    }

    if (pinp->price == -1)
        printf("QUERY %s %s price=none stock=%d\n", pinp->id, pinp->name, stock);
    else
        printf("QUERY %s %s price=%d stock=%d\n", pinp->id, pinp->name, pinp->price, stock);

    for (p = PList; p != NULL; p = p->next)
    {
        if (cmpf(p->id, tid) && p->quantity > 0)
            printf("  #%d qty=%d cost=%d\n", p->batchId, p->quantity, p->unitCost);
    }
}

void REPOf(Product* PList, Pin* pindex, int accRevenue, int accCogs, int accGiftCost)
{
    Pin *sorted = NULL, *pinp;
    Product *p;

    for (pinp = pindex; pinp != NULL; pinp = pinp->next)
    {
        Pin *sn = (Pin*)malloc(sizeof(Pin));
        *sn = *pinp;
        sn->next = NULL;
        if (sorted == NULL || ltf(sn->id, sorted->id))
        {
            sn->next = sorted;
            sorted = sn;
        }
        else
        {
            Pin *cur = sorted;
            while (cur->next != NULL && !ltf(sn->id, cur->next->id))
                cur = cur->next;
            sn->next = cur->next;
            cur->next = sn;
        }
    }

    printf("REPORT\n");
    for (pinp = sorted; pinp != NULL; pinp = pinp->next)
    {
        int stock = 0, value = 0;
        for (p = PList; p != NULL; p = p->next)
        {
            if (cmpf(p->id, pinp->id) && p->quantity > 0)
            {
                stock += p->quantity;
                value += p->quantity * p->unitCost;
            }
        }
        if (stock > 0)
            printf("  %s stock=%d value=%d\n", pinp->id, stock, value);
    }

    while (sorted != NULL)
    {
        Pin *tmp = sorted->next;
        free(sorted);
        sorted = tmp;
    }

    printf("REVENUE %d\n", accRevenue);
    printf("COGS %d\n", accCogs);
    printf("GIFTCOST %d\n", accGiftCost);
    printf("PROFIT %d\n", accRevenue - accCogs - accGiftCost);
}

int SAVEf(const char* filename, Product* PList, Pin* pindex,
          int nextBatchId, int hasPromo, char* reqId, int threshold, char* promId, int discount,
          int accRevenue, int accCogs, int accGiftCost)
{
    FILE *fp = fopen(filename, "w");
    Pin *sorted = NULL, *pinp;
    Product *p;
    int prodCount = 0, batchCount = 0;

    if (fp == NULL) return 1;

    for (pinp = pindex; pinp != NULL; pinp = pinp->next)
    {
        Pin *sn = (Pin*)malloc(sizeof(Pin));
        *sn = *pinp;
        sn->next = NULL;
        ++prodCount;
        if (sorted == NULL || ltf(sn->id, sorted->id))
        {
            sn->next = sorted;
            sorted = sn;
        }
        else
        {
            Pin *cur = sorted;
            while (cur->next != NULL && !ltf(sn->id, cur->next->id))
                cur = cur->next;
            sn->next = cur->next;
            cur->next = sn;
        }
    }

    for (p = PList; p != NULL; p = p->next)
    {
        if (p->quantity > 0) ++batchCount;
    }

    fprintf(fp, "NEXT_BATCH %d\n", nextBatchId);
    fprintf(fp, "PRODUCTS %d\n", prodCount);
    for (pinp = sorted; pinp != NULL; pinp = pinp->next)
    {
        fprintf(fp, "%s %d\n", pinp->id, pinp->price);
        fprintf(fp, "%s\n", pinp->name);
    }

    fprintf(fp, "PROMO %d\n", hasPromo ? 1 : 0);
    if (hasPromo)
        fprintf(fp, "%s %d %s %d\n", reqId, threshold, promId, discount);

    fprintf(fp, "TOTALS %d %d %d\n", accRevenue, accCogs, accGiftCost);
    fprintf(fp, "BATCHES %d\n", batchCount);
    for (pinp = sorted; pinp != NULL; pinp = pinp->next)
    {
        for (p = PList; p != NULL; p = p->next)
        {
            if (cmpf(p->id, pinp->id) && p->quantity > 0)
                fprintf(fp, "%s %d %d %d\n", p->id, p->batchId, p->quantity, p->unitCost);
        }
    }

    while (sorted != NULL)
    {
        Pin *tmp = sorted->next;
        free(sorted);
        sorted = tmp;
    }

    fclose(fp);
    return 0;
}

int LOADf(const char* filename, Product** PList, Pin** pindex, Cart** ctList,
          int* nextBatchId, int* hasPromo, char* reqId, int* threshold, char* promId, int* discount,
          int* accRevenue, int* accCogs, int* accGiftCost)
{
    FILE *fp = fopen(filename, "r");
    char header[32];
    int nNextBatch, prodCount, promoCount, batchCount;
    int rev, cogs, gcost, i;
    Product *newPList = NULL, *tailP = NULL;
    Pin *newPindex = NULL, *tailPin = NULL;

    if (fp == NULL) return 1;

    fscanf(fp, "%s %d", header, &nNextBatch);
    fscanf(fp, "%s %d", header, &prodCount);
    for (i = 0; i < prodCount; ++i)
    {
        Pin *np = (Pin*)malloc(sizeof(Pin));
        int c, k = 0;
        np->id = (char*)malloc(16*sizeof(char));
        np->name = (char*)malloc(32*sizeof(char));
        np->next = NULL;

        fscanf(fp, "%s %d", np->id, &(np->price));
        while ((c = fgetc(fp)) != '\n' && c != EOF);
        while ((c = fgetc(fp)) != '\n' && c != '\r' && c != EOF && k < 31)
            np->name[k++] = (char)c;
        np->name[k] = '\0';
        if (c == '\r') fgetc(fp);

        if (tailPin == NULL) { newPindex = tailPin = np; }
        else { tailPin->next = np; tailPin = np; }
    }

    fscanf(fp, "%s %d", header, &promoCount);
    if (promoCount == 1)
    {
        fscanf(fp, "%s %d %s %d", reqId, threshold, promId, discount);
    }
    else
    {
        reqId[0] = '\0';
        promId[0] = '\0';
        *threshold = 0;
        *discount = 0;
    }

    fscanf(fp, "%s %d %d %d", header, &rev, &cogs, &gcost);
    fscanf(fp, "%s %d", header, &batchCount);
    for (i = 0; i < batchCount; ++i)
    {
        Product *nb = (Product*)malloc(sizeof(Product));
        Pin *pinp;
        nb->id = (char*)malloc(16*sizeof(char));
        nb->name = (char*)malloc(32*sizeof(char));
        nb->price = -1;
        nb->next = NULL;

        fscanf(fp, "%s %d %d %d", nb->id, &(nb->batchId), &(nb->quantity), &(nb->unitCost));
        pinp = findPinf(newPindex, nb->id);
        if (pinp != NULL)
        {
            copyStrf(nb->name, pinp->name);
            nb->price = pinp->price;
        }
        else
        {
            nb->name[0] = '\0';
        }

        if (tailP == NULL) { newPList = tailP = nb; }
        else { tailP->next = nb; tailP = nb; }
    }

    fclose(fp);

    /* Replace current state and close all carts */
    freeLinkf(*PList);
    freePinLinkf(*pindex);
    freeCartLinkf(*ctList);

    *PList = newPList;
    *pindex = newPindex;
    *ctList = NULL;
    *nextBatchId = nNextBatch;
    *hasPromo = promoCount;
    *accRevenue = rev;
    *accCogs = cogs;
    *accGiftCost = gcost;

    return 0;
}

static int containsDogf(const char* name)
{
    int i, j;
    const char target[4] = "dog";
    if (name == NULL) return 0;
    for (i = 0; name[i] != '\0'; ++i)
    {
        for (j = 0; j < 3 && name[i + j] != '\0'; ++j)
        {
            char ch = name[i + j];
            if (ch >= 'A' && ch <= 'Z') ch = (char)(ch + 32);
            if (ch != target[j]) break;
        }
        if (j == 3) return 1;
    }
    return 0;
}

void corgiAttackf(Product** PList, Pin* pindex)
{
    Pin *sorted = NULL, *pinp;
    Product *p;

    for (pinp = pindex; pinp != NULL; pinp = pinp->next)
    {
        Pin *sn = (Pin*)malloc(sizeof(Pin));
        *sn = *pinp;
        sn->next = NULL;
        if (sorted == NULL || ltf(sn->id, sorted->id))
        {
            sn->next = sorted;
            sorted = sn;
        }
        else
        {
            Pin *cur = sorted;
            while (cur->next != NULL && !ltf(sn->id, cur->next->id))
                cur = cur->next;
            sn->next = cur->next;
            cur->next = sn;
        }
    }

    for (pinp = sorted; pinp != NULL; pinp = pinp->next)
    {
        if (containsDogf(pinp->name))
        {
            int munched_any = 0;
            for (p = *PList; p != NULL; p = p->next)
            {
                if (cmpf(p->id, pinp->id) && p->quantity > 0)
                {
                    p->quantity = 0;
                    munched_any = 1;
                }
            }
            if (munched_any)
            {
                printf("CORGI ATTACK! %s was all munched by corgi!\n", pinp->name);
            }
        }
    }

    pruneEmptyBatchesf(PList);

    while (sorted != NULL)
    {
        Pin *tmp = sorted->next;
        free(sorted);
        sorted = tmp;
    }
}

User* findUserf(User* uList, const char* uid)
{
    User* u;
    if (uid == NULL || uid[0] == '\0') return NULL;
    for (u = uList; u != NULL; u = u->next)
    {
        if (cmpf(u->id, (char*)uid)) return u;
    }
    return NULL;
}

int addUserf(User** uList, const char* uid, const char* pwd, User** currentUser)
{
    User* nu;
    if (!isAlphaNumStrf(uid)) return -1;
    if (pwd != NULL && pwd[0] != '\0' && !isAlphaNumStrf(pwd)) return -1;
    if (findUserf(*uList, uid) != NULL)
    {
        printf("ERR USER_ALREADY_EXIST\n");
        return 1;
    }

    nu = (User*)malloc(sizeof(User));
    if (nu == NULL) return -1;
    copyStrf(nu->id, uid);
    if (pwd != NULL && pwd[0] != '\0')
        copyStrf(nu->password, pwd);
    else
        nu->password[0] = '\0';
    nu->spent = 0;
    nu->next = *uList;
    *uList = nu;
    *currentUser = nu;
    return 0;
}

const char* getCustomerLevelStrf(int total)
{
    if (total >= 0 && total <= 4999) return "Customer";
    if (total >= 5000 && total <= 9999) return "VIP";
    return "My Dad";
}

const char* getCustomerTitleStrf(int total)
{
    if (total >= 0 && total <= 4999) return "";
    if (total >= 5000 && total <= 9999) return "VIP ";
    return "Father ";
}

void handleUserCmdLinef(const char* args, User** uList, User** currentUser)
{
    int i = 0;
    char tok1[64], tok2[64], tok3[64];
    int n1 = 0, n2 = 0, n3 = 0;

    if (args == NULL) return;

    while (args[i] == ' ' || args[i] == '\t') ++i;
    if (args[i] == '\0') return;

    while (args[i] != '\0' && args[i] != ' ' && args[i] != '\t' && n1 < 63)
        tok1[n1++] = args[i++];
    tok1[n1] = '\0';

    while (args[i] == ' ' || args[i] == '\t') ++i;
    while (args[i] != '\0' && args[i] != ' ' && args[i] != '\t' && n2 < 63)
        tok2[n2++] = args[i++];
    tok2[n2] = '\0';

    while (args[i] == ' ' || args[i] == '\t') ++i;
    while (args[i] != '\0' && args[i] != ' ' && args[i] != '\t' && n3 < 63)
        tok3[n3++] = args[i++];
    tok3[n3] = '\0';

    /* Case 1: USER # (reset current user back to default inactive asset) */
    if (cmpf(tok1, "#"))
    {
        if (tok2[0] != '\0') return;
        *currentUser = NULL;
        return;
    }

    /* Case 2: USER $ (print current user spending and level) */
    if (cmpf(tok1, "$"))
    {
        if (tok2[0] != '\0') return;
        if (*currentUser != NULL)
        {
            printf("%s has spent %d so far. Current customer level: %s\n",
                   (*currentUser)->id, (*currentUser)->spent,
                   getCustomerLevelStrf((*currentUser)->spent));
        }
        return;
    }

    /* Case 3: USER @ <USER_ID> [PASSWORD] */
    if (cmpf(tok1, "@"))
    {
        if (tok2[0] == '\0') return;
        addUserf(uList, tok2, tok3, currentUser);
        return;
    }

    /* Case 4: USER <USER_ID> [PASSWORD] (switch current user) */
    {
        User* target = findUserf(*uList, tok1);
        if (target == NULL)
        {
            printf("ERR USER_NOT_FOUND\n");
            return;
        }
        if (target->password[0] != '\0' && tok2[0] != '\0' && !cmpf(target->password, tok2))
        {
            printf("PASSWORD INCORRECT\n");
            return;
        }
        *currentUser = target;
    }
}

void recordUserSpendf(User* uList, const char* userId, int amount)
{
    User* u = findUserf(uList, userId);
    if (u != NULL)
    {
        u->spent += amount;
    }
}

void freeUserLinkf(User* h)
{
    while (h != NULL)
    {
        User* nxt = h->next;
        free(h);
        h = nxt;
    }
}

Stock* cfstockf(Product* PList, char* tid, int tamount)
{
    Stock* stp, *nwe;
    Product* p;
    int remain;
    stp = NULL;
    remain = tamount;
    for (p = PList; (p != NULL); p = p->next)
    {
        if (cmpf(p->id, tid))
        {
            remain = remain - (p->quantity);
            nwe = (Stock*)malloc(sizeof(Stock));
            nwe->next = stp;
            nwe->ptr = p;
            stp = nwe;
        }
    }
    if (remain > 0)
    {
        for (nwe = stp; nwe != NULL; ) { stp = nwe; nwe = nwe->next; free(stp); }
        stp = NULL;
    }
    return stp;
}

void cstotalf(Product* PDList, int price, int discount)
{
    Product* p;
    for (p = PDList; p != NULL; p = p->next)
        p->price = (price * (p->quantity) * discount + 50) / 100;
}

void freeLinkf(Product* h)
{
    if (!h) return;
    Product* c, *p;
    c = h;
    while (c->next)
    {
        p = c;
        c = c->next;
        free(p->id);
        free(p->name);
        free(p);
    }
    free(c->id);
    free(c->name);
    free(c);
}

void freePinLinkf(Pin* h)
{
    while (h != NULL)
    {
        Pin* nxt = h->next;
        free(h->id);
        free(h->name);
        free(h);
        h = nxt;
    }
}

void freeCartLinkf(Cart* h)
{
    while (h != NULL)
    {
        Cart* nxt_c = h->next;
        Product* item = h->item;
        while (item != NULL)
        {
            Product* nxt_i = item->next;
            free(item->id);
            free(item->name);
            free(item);
            item = nxt_i;
        }
        free(h->id);
        free(h->userId);
        free(h);
        h = nxt_c;
    }
}