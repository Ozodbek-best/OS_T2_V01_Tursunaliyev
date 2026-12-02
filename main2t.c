#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define BUF   64
#define MAX_N 1000000          /* ruxsat etilgan eng katta o'lcham */

/* ---------- Kiritishni tekshirish (1-topshiriqdagi bilan bir xil) ---------- */

static int oqishButun(const char *taklif, int *natija)
{
    char buf[BUF];
    char *tugash;
    long long qiymat;

    printf("%s", taklif);
    if (fgets(buf, sizeof buf, stdin) == NULL) {
        printf("Xato: kiritish o'qilmadi.\n");
        return 0;
    }
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        printf("Xato: kiritilgan qator juda uzun.\n");
        return 0;
    }
    *(buf + strcspn(buf, "\n")) = '\0';

    errno = 0;
    qiymat = strtoll(buf, &tugash, 10);
    if (tugash == buf) {
        printf("Xato: son kiritilmadi (raqam o'rniga boshqa belgi).\n");
        return 0;
    }
    while (isspace((unsigned char)*tugash)) {
        tugash++;
    }
    if (*tugash != '\0') {
        printf("Xato: butun son o'rniga noto'g'ri belgilar bor.\n");
        return 0;
    }
    if (errno == ERANGE || qiymat < INT_MIN || qiymat > INT_MAX) {
        printf("Xato: son int oralig'iga sig'maydi.\n");
        return 0;
    }
    *natija = (int)qiymat;
    return 1;
}

/* ---------- Dinamik xotira bilan ishlash ---------- */

/* Pointerni (*p) o'zgartiradi, shuning uchun int ** olinadi.
   Muvaffaqiyatli bo'lsa 1, aks holda 0 qaytaradi. */
static int xotiraAjrat(int **p, int n)
{
    *p = malloc((size_t)n * sizeof **p);
    if (*p == NULL) {
        printf("Xato: xotira ajratib bo'lmadi.\n");
        return 0;
    }
    return 1;
}

/* Xotirani bo'shatadi va pointerni NULL ga tenglaydi (dangling pointerdan saqlanish). */
static void xotiraBoshat(int **p)
{
    free(*p);
    *p = NULL;
}

/* ---------- Asosiy ishlar (faqat pointer arifmetikasi, [] yo'q) ---------- */

static int massivniOqish(int *boshi, int n)
{
    char taklif[32];

    for (int *p = boshi; p < boshi + n; p++) {
        snprintf(taklif, sizeof taklif, "  a[%d] = ", (int)(p - boshi) + 1);
        if (!oqishButun(taklif, p)) {
            return 0;
        }
    }
    return 1;
}

static void massivniChiqarish(const char *sarlavha, const int *boshi, int n)
{
    printf("%s", sarlavha);
    for (const int *p = boshi; p < boshi + n; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

/* Massivni joyida teskari qiladi: ikki pointer chetlardan o'rtaga yuradi. */
static void teskariTartib(int *boshi, int n)
{
    int *chap = boshi;
    int *ong  = boshi + n - 1;

    while (chap < ong) {
        int t = *chap;
        *chap = *ong;
        *ong  = t;
        chap++;
        ong--;
    }
}

/* ---------- main ---------- */

int main(void)
{
    int n;
    int *a = NULL;

    if (!oqishButun("Massiv o'lchami: ", &n)) {
        return 1;
    }
    if (n <= 0 || n > MAX_N) {
        printf("Xato: o'lcham 1 dan %d gacha bo'lishi kerak.\n", MAX_N);
        return 1;
    }

    if (!xotiraAjrat(&a, n)) {
        return 1;
    }

    printf("%d ta butun son kiriting:\n", n);
    if (!massivniOqish(a, n)) {
        xotiraBoshat(&a);               /* xatoda ham xotirani bo'shatamiz */
        return 1;
    }

    massivniChiqarish("Asl massiv   : ", a, n);
    teskariTartib(a, n);
    massivniChiqarish("Teskari massiv: ", a, n);

    printf("Heap manzili (a ichidagi qiymat): %p\n", (void *)a);
    printf("a o'zgaruvchisining manzili (stek): %p\n", (void *)&a);

    xotiraBoshat(&a);
    return 0;
}