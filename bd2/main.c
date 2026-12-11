
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AIL 100
#define FAIL_ZAM "data/zolgokh.txt"

typedef struct {
    char ner[50];
    char khayag[80];
    int zolgokhOdor;
    int zochidToo;
} Ail;


int zovTooAvah(const char *asuult, int dood, int deed);
void morUnshih(const char *asuult, char *utga, int khemjee);
void failaasAchaalah(Ail *jagsaalt, int *too);
void faildKhadgalah(const Ail *jagsaalt, int too);
void ailNemeh(Ail *jagsaalt, int *too);
void jagsaaltKharah(const Ail *jagsaalt, int too);
void nereerKhaikh(const Ail *jagsaalt, int too);
void odoroorErembeleh(Ail *jagsaalt, int too);
int niitZochidRec(const Ail *jagsaalt, int index);
void khunsniiTootsoo(const Ail *jagsaalt, int too);

int main() {
    Ail jagsaalt[MAX_AIL];
    int too = 0;
    int songolt;

    failaasAchaalah(jagsaalt, &too);

    do {
        printf("\n=== ЗОЛГОЛТЫН ТӨЛӨВЛӨГЧ ===\n");
        printf("1. Шинэ айл бүртгэх\n");
        printf("2. Бүх айлын хуваарь харах\n");
        printf("3. Айлын нэрээр хайх\n");
        printf("4. Золгох өдрөөр эрэмбэлэх\n");
        printf("5. Хүнсний нийт тооцоо (Бууз, Мах, Гурил)\n");
        printf("0. Хадгалаад гарах\n");
        songolt = zovTooAvah("Сонголт: ", 0, 5);

        switch (songolt) {
            case 1: ailNemeh(jagsaalt, &too); break;
            case 2: jagsaaltKharah(jagsaalt, too); break;
            case 3: nereerKhaikh(jagsaalt, too); break;
            case 4: odoroorErembeleh(jagsaalt, too); break;
            case 5: khunsniiTootsoo(jagsaalt, too); break;
            case 0: faildKhadgalah(jagsaalt, too); printf("Өгөгдөл хадгалагдлаа. Баяртай!\n"); break;
        }
    } while (songolt != 0);

    return 0;
}


int zovTooAvah(const char *asuult, int dood, int deed) {
    char mor[128];
    int utga;
    while (1) {
        printf("%s", asuult);
        if (fgets(mor, sizeof(mor), stdin) != NULL) {
            if (sscanf(mor, "%d", &utga) == 1 && utga >= dood && utga <= deed) {
                return utga;
            }
        }
        printf("Алдаа: %d - %d хооронд бүхэл тоо оруулна уу!\n", dood, deed);
    }
}


void morUnshih(const char *asuult, char *utga, int khemjee) {
    while (1) {
        printf("%s", asuult);
        if (fgets(utga, khemjee, stdin) != NULL) {
            utga[strcspn(utga, "\r\n")] = '\0';
            if (strlen(utga) > 0) return;
        }
        printf("Алдаа: Хоосон байж болохгүй!\n");
    }
}


void failaasAchaalah(Ail *jagsaalt, int *too) {
    FILE *fp = fopen(FAIL_ZAM, "r");
    if (fp == NULL) return;

    *too = 0;
    while (*too < MAX_AIL &&
           fscanf(fp, " %49[^|]|%79[^|]|%d|%d\n",
                  jagsaalt[*too].ner,
                  jagsaalt[*too].khayag,
                  &jagsaalt[*too].zolgokhOdor,
                  &jagsaalt[*too].zochidToo) == 4) {
        (*too)++;
    }
    fclose(fp);
}

void faildKhadgalah(const Ail *jagsaalt, int too) {
    FILE *fp = fopen(FAIL_ZAM, "w");
    if (fp == NULL) {
        printf("Анхаар: %s файл руу бичиж чадсангүй (data хавтас байгаа эсэхийг шалгана уу).\n", FAIL_ZAM);
        return;
    }
    for (int i = 0; i < too; i++) {
        fprintf(fp, "%s|%s|%d|%d\n", jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
    }
    fclose(fp);
}


void ailNemeh(Ail *jagsaalt, int *too) {
    if (*too >= MAX_AIL) {
        printf("Жагсаалт дүүрсэн байна!\n");
        return;
    }
    Ail shineAil;
    morUnshih("Айлын нэр: ", shineAil.ner, sizeof(shineAil.ner));
    morUnshih("Хаяг: ", shineAil.khayag, sizeof(shineAil.khayag));
    shineAil.zolgokhOdor = zovTooAvah("Золгох өдөр (Шинийн 1-15): ", 1, 15);
    shineAil.zochidToo = zovTooAvah("Зочдын тоо: ", 1, 200);

    strcpy(jagsaalt[*too].ner, shineAil.ner);
    strcpy(jagsaalt[*too].khayag, shineAil.khayag);
    jagsaalt[*too].zolgokhOdor = shineAil.zolgokhOdor;
    jagsaalt[*too].zochidToo = shineAil.zochidToo;
    (*too)++;

    printf("Амжилттай бүртгэгдлээ!\n");
}


void jagsaaltKharah(const Ail *jagsaalt, int too) {
    if (too == 0) {
        printf("Бүртгэлтэй айл алга байна.\n");
        return;
    }
    printf("\n%-4s %-20s %-25s %-12s %-8s\n", "№", "Айлын нэр", "Хаяг", "Өдөр", "Зочид");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < too; i++) {
        printf("%-4d %-20s %-25s Шинийн %-5d %-8d\n",
               i + 1, jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
    }
}


void nereerKhaikh(const Ail *jagsaalt, int too) {
    if (too == 0) {
        printf("Хайх өгөгдөл алга байна.\n");
        return;
    }
    char khaikhNer[50];
    morUnshih("Хайх айлын нэр: ", khaikhNer, sizeof(khaikhNer));

    int oldson = 0;
    for (int i = 0; i < too; i++) {
        if (strcmp(jagsaalt[i].ner, khaikhNer) == 0 || strstr(jagsaalt[i].ner, khaikhNer) != NULL) {
            printf("-> Олдлоо: %s | Хаяг: %s | Шинийн %d | Зочид: %d\n",
                   jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
            oldson++;
        }
    }
    if (!oldson) printf("'%s' нэртэй айл олдсонгүй.\n", khaikhNer);
}


void odoroorErembeleh(Ail *jagsaalt, int too) {
    if (too < 2) {
        printf("Эрэмбэлэхэд хангалттай өгөгдөл алга.\n");
        return;
    }
    for (int i = 0; i < too - 1; i++) {
        for (int j = 0; j < too - i - 1; j++) {
            if (jagsaalt[j].zolgokhOdor > jagsaalt[j + 1].zolgokhOdor) {
                Ail tur = jagsaalt[j];
                jagsaalt[j] = jagsaalt[j + 1];
                jagsaalt[j + 1] = tur;
            }
        }
    }
    printf("Золгох өдрөөр амжилттай эрэмбэллээ!\n");
    jagsaaltKharah(jagsaalt, too);
}


int niitZochidRec(const Ail *jagsaalt, int index) {
    if (index < 0) return 0;
    return jagsaalt[index].zochidToo + niitZochidRec(jagsaalt, index - 1);
}

void khunsniiTootsoo(const Ail *jagsaalt, int too) {
    int niitZochid = niitZochidRec(jagsaalt, too - 1);
    int niitBuuz = niitZochid * 15;
    double makhKg = (niitBuuz / 100.0) * 1.5;
    double gurilKg = (niitBuuz / 100.0) * 1.0;

    printf("\n--- ХҮНСНИЙ НИЙТ ТООЦОО ---\n");
    printf("Нийт зочдын тоо: %d хүн\n", niitZochid);
    printf("Шаардлагатай бууз: %d ширхэг (1 хүнд 15 ш)\n", niitBuuz);
    printf("Шаардлагатай мах: %.2f кг\n", makhKg);
 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AIL 100
#define FAIL_ZAM "data/zolgokh.txt"

typedef struct {
    char ner[50];
    char khayag[80];
    int zolgokhOdor;
    int zochidToo;
} Ail;


int zovTooAvah(const char *asuult, int dood, int deed);
void morUnshih(const char *asuult, char *utga, int khemjee);
void failaasAchaalah(Ail *jagsaalt, int *too);
void faildKhadgalah(const Ail *jagsaalt, int too);
void ailNemeh(Ail *jagsaalt, int *too);
void jagsaaltKharah(const Ail *jagsaalt, int too);
void nereerKhaikh(const Ail *jagsaalt, int too);
void odoroorErembeleh(Ail *jagsaalt, int too);
int niitZochidRec(const Ail *jagsaalt, int index);
void khunsniiTootsoo(const Ail *jagsaalt, int too);

int main() {
    Ail jagsaalt[MAX_AIL];
    int too = 0;
    int songolt;

    failaasAchaalah(jagsaalt, &too);

    do {
        printf("\n=== ЗОЛГОЛТЫН ТӨЛӨВЛӨГЧ ===\n");
        printf("1. Шинэ айл бүртгэх\n");
        printf("2. Бүх айлын хуваарь харах\n");
        printf("3. Айлын нэрээр хайх\n");
        printf("4. Золгох өдрөөр эрэмбэлэх\n");
        printf("5. Хүнсний нийт тооцоо (Бууз, Мах, Гурил)\n");
        printf("0. Хадгалаад гарах\n");
        songolt = zovTooAvah("Сонголт: ", 0, 5);

        switch (songolt) {
            case 1: ailNemeh(jagsaalt, &too); break;
            case 2: jagsaaltKharah(jagsaalt, too); break;
            case 3: nereerKhaikh(jagsaalt, too); break;
            case 4: odoroorErembeleh(jagsaalt, too); break;
            case 5: khunsniiTootsoo(jagsaalt, too); break;
            case 0: faildKhadgalah(jagsaalt, too); printf("Өгөгдөл хадгалагдлаа. Баяртай!\n"); break;
        }
    } while (songolt != 0);

    return 0;
}


int zovTooAvah(const char *asuult, int dood, int deed) {
    char mor[128];
    int utga;
    while (1) {
        printf("%s", asuult);
        if (fgets(mor, sizeof(mor), stdin) != NULL) {
            if (sscanf(mor, "%d", &utga) == 1 && utga >= dood && utga <= deed) {
                return utga;
            }
        }
        printf("Алдаа: %d - %d хооронд бүхэл тоо оруулна уу!\n", dood, deed);
    }
}


void morUnshih(const char *asuult, char *utga, int khemjee) {
    while (1) {
        printf("%s", asuult);
        if (fgets(utga, khemjee, stdin) != NULL) {
            utga[strcspn(utga, "\r\n")] = '\0';
            if (strlen(utga) > 0) return;
        }
        printf("Алдаа: Хоосон байж болохгүй!\n");
    }
}


void failaasAchaalah(Ail *jagsaalt, int *too) {
    FILE *fp = fopen(FAIL_ZAM, "r");
    if (fp == NULL) return;

    *too = 0;
    while (*too < MAX_AIL &&
           fscanf(fp, " %49[^|]|%79[^|]|%d|%d\n",
                  jagsaalt[*too].ner,
                  jagsaalt[*too].khayag,
                  &jagsaalt[*too].zolgokhOdor,
                  &jagsaalt[*too].zochidToo) == 4) {
        (*too)++;
    }
    fclose(fp);
}

void faildKhadgalah(const Ail *jagsaalt, int too) {
    FILE *fp = fopen(FAIL_ZAM, "w");
    if (fp == NULL) {
        printf("Анхаар: %s файл руу бичиж чадсангүй (data хавтас байгаа эсэхийг шалгана уу).\n", FAIL_ZAM);
        return;
    }
    for (int i = 0; i < too; i++) {
        fprintf(fp, "%s|%s|%d|%d\n", jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
    }
    fclose(fp);
}


void ailNemeh(Ail *jagsaalt, int *too) {
    if (*too >= MAX_AIL) {
        printf("Жагсаалт дүүрсэн байна!\n");
        return;
    }
    Ail shineAil;
    morUnshih("Айлын нэр: ", shineAil.ner, sizeof(shineAil.ner));
    morUnshih("Хаяг: ", shineAil.khayag, sizeof(shineAil.khayag));
    shineAil.zolgokhOdor = zovTooAvah("Золгох өдөр (Шинийн 1-15): ", 1, 15);
    shineAil.zochidToo = zovTooAvah("Зочдын тоо: ", 1, 200);

    strcpy(jagsaalt[*too].ner, shineAil.ner);
    strcpy(jagsaalt[*too].khayag, shineAil.khayag);
    jagsaalt[*too].zolgokhOdor = shineAil.zolgokhOdor;
    jagsaalt[*too].zochidToo = shineAil.zochidToo;
    (*too)++;

    printf("Амжилттай бүртгэгдлээ!\n");
}


void jagsaaltKharah(const Ail *jagsaalt, int too) {
    if (too == 0) {
        printf("Бүртгэлтэй айл алга байна.\n");
        return;
    }
    printf("\n%-4s %-20s %-25s %-12s %-8s\n", "№", "Айлын нэр", "Хаяг", "Өдөр", "Зочид");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < too; i++) {
        printf("%-4d %-20s %-25s Шинийн %-5d %-8d\n",
               i + 1, jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
    }
}


void nereerKhaikh(const Ail *jagsaalt, int too) {
    if (too == 0) {
        printf("Хайх өгөгдөл алга байна.\n");
        return;
    }
    char khaikhNer[50];
    morUnshih("Хайх айлын нэр: ", khaikhNer, sizeof(khaikhNer));

    int oldson = 0;
    for (int i = 0; i < too; i++) {
        if (strcmp(jagsaalt[i].ner, khaikhNer) == 0 || strstr(jagsaalt[i].ner, khaikhNer) != NULL) {
            printf("-> Олдлоо: %s | Хаяг: %s | Шинийн %d | Зочид: %d\n",
                   jagsaalt[i].ner, jagsaalt[i].khayag, jagsaalt[i].zolgokhOdor, jagsaalt[i].zochidToo);
            oldson++;
        }
    }
    if (!oldson) printf("'%s' нэртэй айл олдсонгүй.\n", khaikhNer);
}


void odoroorErembeleh(Ail *jagsaalt, int too) {
    if (too < 2) {
        printf("Эрэмбэлэхэд хангалттай өгөгдөл алга.\n");
        return;
    }
    for (int i = 0; i < too - 1; i++) {
        for (int j = 0; j < too - i - 1; j++) {
            if (jagsaalt[j].zolgokhOdor > jagsaalt[j + 1].zolgokhOdor) {
                Ail tur = jagsaalt[j];
                jagsaalt[j] = jagsaalt[j + 1];
                jagsaalt[j + 1] = tur;
            }
        }
    }
    printf("Золгох өдрөөр амжилттай эрэмбэллээ!\n");
    jagsaaltKharah(jagsaalt, too);
}


int niitZochidRec(const Ail *jagsaalt, int index) {
    if (index < 0) return 0;
    return jagsaalt[index].zochidToo + niitZochidRec(jagsaalt, index - 1);
}

void khunsniiTootsoo(const Ail *jagsaalt, int too) {
    int niitZochid = niitZochidRec(jagsaalt, too - 1);
    int niitBuuz = niitZochid * 15;
    double makhKg = (niitBuuz / 100.0) * 1.5;
    double gurilKg = (niitBuuz / 100.0) * 1.0;

    printf("\n--- ХҮНСНИЙ НИЙТ ТООЦОО ---\n");
    printf("Нийт зочдын тоо: %d хүн\n", niitZochid);
    printf("Шаардлагатай бууз: %d ширхэг (1 хүнд 15 ш)\n", niitBuuz);
    printf("Шаардлагатай мах: %.2f кг\n", makhKg);
    printf("Шаардлагатай гурил: %.2f кг\n", gurilKg);
}

}
