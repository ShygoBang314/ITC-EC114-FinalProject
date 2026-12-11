#include "store.h"

int main()
{
    Product* pdList;
    char cmd, c1, c2;
    char* oc1, *ocp;
    FILE* fp;
    int o1;
    Cart* ctList, *carget;
    Pin* Pindex;
    User* userList = NULL;
    User* currentUser = NULL;
    int nextBatchId = 1;
    int accRevenue = 0, accCogs = 0, accGiftCost = 0;
    int hasPromo = 0;

    struct
    {
        char* promotedId; int discount; /*percented*/
        char* requirementId; int threshold;
    } Promotion;

    pdList = NULL;
    ctList = NULL;
    Pindex = NULL;
    Promotion.promotedId = (char*)malloc(16*sizeof(char));
    Promotion.requirementId = (char*)malloc(16*sizeof(char));
    Promotion.promotedId[0] = '\0';
    Promotion.requirementId[0] = '\0';
    Promotion.threshold = 0;
    Promotion.discount = 0;

    for (;;)
    {
        /*GetCommand*/
        if (scanf(" %c", &cmd) != 1) break;

        if (LOW(cmd) == 'i')
        {
            /*IMPORT <file>*/
            int importedCount = 0;
            while ((c1 = getchar()) != ' ' && c1 != EOF);
            oc1 = (char*)malloc(FNLENGTH*sizeof(char));
            ocp = oc1;
            while ((c1 = getchar()) != '\n' && c1 != '\r' && c1 != EOF)
                *ocp++ = c1;
            *ocp = '\0';

            if ((fp = fopen(oc1, "r")) == NULL)
            {
                printf("ERR FILE_OPEN\n");
                free(oc1);
                continue;
            }
            pdList = IMPf(fp, pdList, &Pindex, &nextBatchId, &importedCount);
            fclose(fp);
            printf("OK IMPORT %d\n", importedCount);
            free(oc1);
        }
        else if (LOW(cmd) == 'p')
        {
            getchar();
            cmd = getchar();
            if (LOW(cmd) == 'i')
            {
                /*PRICE <pid> <price>*/
                while ((c1 = getchar()) != ' ' && c1 != EOF);
                oc1 = (char*)malloc(16*sizeof(char));
                ocp = oc1;
                while ((cmd = getchar()) != ' ' && cmd != EOF) *ocp++ = cmd;
                *ocp = '\0';
                scanf("%d", &o1);

                if (PRIf(Pindex, oc1, o1))
                    printf("ERR NO_PRODUCT\n");
                else
                    printf("OK PRICE %s %d\n", oc1, o1);
                free(oc1);
            }
            else if (LOW(cmd) == 'o')
            {
                /*PROMO <A> <N> <B> <P>*/
                while ((c1 = getchar()) != ' ' && c1 != EOF);
                ocp = Promotion.requirementId;
                while ((cmd = getchar()) != ' ' && cmd != EOF) *ocp++ = cmd;
                *ocp = '\0';
                scanf("%d", &(Promotion.threshold));
                getchar();
                ocp = Promotion.promotedId;
                while ((cmd = getchar()) != ' ' && cmd != EOF) *ocp++ = cmd;
                *ocp = '\0';
                scanf("%d", &(Promotion.discount));
                hasPromo = 1;
                printf("OK PROMO\n");
            }
        }
        else if (LOW(cmd) == 'c')
        {
            char cbuf[16];
            int ci = 0;
            cbuf[ci++] = LOW(cmd);
            while ((c1 = getchar()) != ' ' && c1 != '\n' && c1 != '\r' && c1 != EOF && ci < 15)
            {
                cbuf[ci++] = LOW(c1);
            }
            cbuf[ci] = '\0';

            if (cmpf(cbuf, "cart"))
            {
                /*CART <cid>*/
                oc1 = (char*)malloc(16*sizeof(char));
                ocp = oc1;
                while ((cmd = getchar()) != '\n' && cmd != '\r' && cmd != EOF)
                    *ocp++ = cmd;
                *ocp = '\0';
                ctList = CARf(ctList, oc1, (currentUser != NULL) ? currentUser->id : NULL);
                printf("OK CART %s\n", oc1);
            }
            else if (cmpf(cbuf, "checkout"))
            {
                /*CHECKOUT <cid>*/
                int cout_status;
                int total = 0, cost = 0, gift_cost = 0, profit = 0;
                int gift_count = 0, gift_short = 0, gi;
                Cart *prev_cart = NULL, *cur_cart;
                Product *pp, *cp;
                char err_pid[16];
                char gift_pids[1005][16];
                int gift_costs[1005];

                oc1 = (char*)malloc(16*sizeof(char));
                ocp = oc1;
                while ((cmd = getchar()) != '\n' && cmd != '\r' && cmd != EOF)
                    *ocp++ = cmd;
                *ocp = '\0';

                prev_cart = NULL;
                for (carget = ctList; (carget != NULL) && (cmpf(carget->id, oc1) == 0); prev_cart = carget, carget = carget->next);

                if (carget == NULL)
                {
                    printf("ERR NO_CART\n");
                }
                else
                {
                    err_pid[0] = '\0';
                    cout_status = COUTf(&pdList, carget, Pindex,
                                        Promotion.requirementId, Promotion.threshold,
                                        Promotion.promotedId, Promotion.discount,
                                        &total, &cost, &gift_cost, &profit,
                                        gift_pids, gift_costs, &gift_count, &gift_short,
                                        &accRevenue, &accCogs, &accGiftCost, err_pid);

                    if (cout_status == 2)
                    {
                        printf("ERR NO_PRODUCT\n");
                    }
                    else if (cout_status == 3)
                    {
                        printf("ERR INSUFFICIENT %s\n", err_pid);
                    }
                    else if (cout_status == 4)
                    {
                        printf("ERR NO_PRICE\n");
                    }
                    else if (cout_status == 0)
                    {
                        Product *sorted_head = NULL;
                        int req_qty = 0;

                        if (carget->userId != NULL)
                        {
                            recordUserSpendf(userList, carget->userId, total);
                        }

                        for (cp = carget->item; cp != NULL; cp = cp->next)
                        {
                            Product *sn = (Product*)malloc(sizeof(Product));
                            *sn = *cp;
                            sn->next = NULL;
                            if (sorted_head == NULL || ltf(sn->id, sorted_head->id))
                            {
                                sn->next = sorted_head;
                                sorted_head = sn;
                            }
                            else
                            {
                                Product *sp_cur = sorted_head;
                                while (sp_cur->next != NULL && !ltf(sn->id, sp_cur->next->id))
                                    sp_cur = sp_cur->next;
                                sn->next = sp_cur->next;
                                sp_cur->next = sn;
                            }
                        }

                        for (cp = carget->item; cp != NULL; cp = cp->next)
                        {
                            if (hasPromo && Promotion.discount > 0 && cmpf(cp->id, Promotion.requirementId))
                                req_qty += cp->quantity;
                        }

                        printf("RECEIPT %s\n", carget->id);
                        if (currentUser != NULL)
                        {
                            printf("%sUSER: %s\n",
                                   getCustomerTitleStrf(currentUser->spent),
                                   currentUser->id);
                        }

                        for (cp = sorted_head; cp != NULL; cp = cp->next)
                        {
                            int unit_price = 0, subtotal = 0, p_pct = 100;
                            Pin *pinp = findPinf(Pindex, cp->id);
                            if (pinp != NULL) unit_price = pinp->price;

                            if (hasPromo && Promotion.discount > 0 && cmpf(cp->id, Promotion.promotedId) && req_qty >= Promotion.threshold)
                                p_pct = Promotion.discount;

                            subtotal = (unit_price * cp->quantity * p_pct + 50) / 100;
                            if (p_pct != 100)
                                printf("  %s x%d @%d *%d%% = %d\n", cp->id, cp->quantity, unit_price, p_pct, subtotal);
                            else
                                printf("  %s x%d @%d = %d\n", cp->id, cp->quantity, unit_price, subtotal);
                        }

                        while (sorted_head != NULL)
                        {
                            Product *tmp_s = sorted_head->next;
                            free(sorted_head);
                            sorted_head = tmp_s;
                        }

                        printf("TOTAL %d\n", total);
                        printf("COST %d\n", cost);
                        if (gift_count > 0)
                        {
                            for (gi = 0; gi < gift_count; ++gi)
                                printf("GIFT %s @%d\n", gift_pids[gi], gift_costs[gi]);
                        }
                        else
                        {
                            printf("GIFT none\n");
                        }
                        if (gift_short > 0)
                        {
                            printf("GIFT_SHORT %d\n", gift_short);
                        }
                        printf("PROFIT %d\n", profit);
                    }

                    /* Close cart whether checkout succeeded or failed */
                    cur_cart = carget;
                    if (prev_cart == NULL)
                        ctList = cur_cart->next;
                    else
                        prev_cart->next = cur_cart->next;

                    for (pp = cur_cart->item; pp != NULL; )
                    {
                        Product *nxt_item = pp->next;
                        free(pp->id);
                        free(pp->name);
                        free(pp);
                        pp = nxt_item;
                    }
                    free(cur_cart->id);
                    free(cur_cart->userId);
                    free(cur_cart);
                }
                free(oc1);
            }
            else if (cmpf(cbuf, "corgi"))
            {
                /*CORGI*/
                while (c1 != '\n' && c1 != EOF) c1 = getchar();
                corgiAttackf(&pdList, Pindex);
            }
            else
            {
                while (c1 != '\n' && c1 != EOF) c1 = getchar();
            }
        }
        else if (LOW(cmd) == 'a')
        {
            /*ADD <cid> <pid> <qty>*/
            while ((c1 = getchar()) != ' ' && c1 != EOF);
            oc1 = (char*)malloc(16*sizeof(char));
            ocp = oc1;
            while ((cmd = getchar()) != ' ' && cmd != EOF)
                *ocp++ = cmd;
            *ocp = '\0';
            for (carget = ctList; (carget != NULL) && (cmpf(carget->id, oc1) == 0); carget = carget->next);
            if (carget != NULL)
            {
                char* pid_buf = (char*)malloc(16*sizeof(char));
                ocp = pid_buf;
                while ((cmd = getchar()) != ' ' && cmd != EOF)
                    *ocp++ = cmd;
                *ocp = '\0';
                scanf("%d", &o1);

                if (findPinf(Pindex, pid_buf) == NULL)
                {
                    printf("ERR NO_PRODUCT\n");
                    free(pid_buf);
                }
                else
                {
                    Product *chk_p;
                    carget->item = ADDf(carget->item, pid_buf, o1);
                    for (chk_p = carget->item; chk_p != NULL && !cmpf(chk_p->id, pid_buf); chk_p = chk_p->next);
                    printf("OK ADD %s %s %d\n", carget->id, chk_p->id, chk_p->quantity);
                }
            }
            else
            {
                while ((c1 = getchar()) != '\n' && c1 != EOF);
                printf("ERR NO_CART\n");
            }
            free(oc1);
        }
        else if (LOW(cmd) == 'q')
        {
            c1 = getchar();
            c2 = getchar();
            if (LOW(c1) == 'u' && LOW(c2) == 'e')
            {
                /*QUERY <pid>*/
                while ((c1 = getchar()) != ' ' && c1 != EOF);
                oc1 = (char*)malloc(16*sizeof(char));
                ocp = oc1;
                while ((cmd = getchar()) != '\n' && cmd != '\r' && cmd != EOF)
                    *ocp++ = cmd;
                *ocp = '\0';
                QUERf(pdList, Pindex, oc1);
                free(oc1);
            }
            else if (LOW(c1) == 'u' && LOW(c2) == 'i')
            {
                /*QUIT*/
                freeLinkf(pdList);
                free(Promotion.promotedId);
                free(Promotion.requirementId);
                freeCartLinkf(ctList);
                freePinLinkf(Pindex);
                freeUserLinkf(userList);
                printf("BYE\n");
                return 0;
            }
        }
        else if (LOW(cmd) == 'r')
        {
            /*REPORT*/
            while ((c1 = getchar()) != '\n' && c1 != EOF);
            REPOf(pdList, Pindex, accRevenue, accCogs, accGiftCost);
        }
        else if (LOW(cmd) == 's')
        {
            /*SAVE <file>*/
            while ((c1 = getchar()) != ' ' && c1 != EOF);
            oc1 = (char*)malloc(FNLENGTH*sizeof(char));
            ocp = oc1;
            while ((c1 = getchar()) != '\n' && c1 != '\r' && c1 != EOF)
                *ocp++ = c1;
            *ocp = '\0';

            if (SAVEf(oc1, pdList, Pindex, nextBatchId, hasPromo,
                      Promotion.requirementId, Promotion.threshold, Promotion.promotedId, Promotion.discount,
                      accRevenue, accCogs, accGiftCost) == 0)
            {
                printf("OK SAVE\n");
            }
            else
            {
                printf("ERR FILE_OPEN\n");
            }
            free(oc1);
        }
        else if (LOW(cmd) == 'l')
        {
            /*LOAD <file>*/
            while ((c1 = getchar()) != ' ' && c1 != EOF);
            oc1 = (char*)malloc(FNLENGTH*sizeof(char));
            ocp = oc1;
            while ((c1 = getchar()) != '\n' && c1 != '\r' && c1 != EOF)
                *ocp++ = c1;
            *ocp = '\0';

            if (LOADf(oc1, &pdList, &Pindex, &ctList, &nextBatchId, &hasPromo,
                      Promotion.requirementId, &Promotion.threshold, Promotion.promotedId, &Promotion.discount,
                      &accRevenue, &accCogs, &accGiftCost) == 0)
            {
                printf("OK LOAD\n");
            }
            else
            {
                printf("ERR FILE_OPEN\n");
            }
            free(oc1);
        }
        else if (LOW(cmd) == 'u')
        {
            /*USER command (case-insensitive)*/
            char ubuf[128];
            int ui = 0;
            ubuf[ui++] = LOW(cmd);
            while ((c1 = getchar()) != ' ' && c1 != '\n' && c1 != '\r' && c1 != EOF && ui < 127)
            {
                ubuf[ui++] = LOW(c1);
            }
            ubuf[ui] = '\0';

            if (cmpf(ubuf, "user"))
            {
                char uargs[128];
                int ai = 0;
                if (c1 == ' ')
                {
                    while ((c1 = getchar()) != '\n' && c1 != '\r' && c1 != EOF && ai < 127)
                    {
                        uargs[ai++] = c1;
                    }
                }
                uargs[ai] = '\0';
                handleUserCmdLinef(uargs, &userList, &currentUser);
            }
            else
            {
                while (c1 != '\n' && c1 != '\r' && c1 != EOF) c1 = getchar();
            }
        }
    }
    return 0;
}