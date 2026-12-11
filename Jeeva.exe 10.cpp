#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ELIGIBLE 1
#define MERIT 2
struct Student {
 char name[30];
 char category[20];
 int income;
 int flag;
};
union Contact {
 long long phone;
};
int total(int a[], int n) {
 if (n == 0)
 return 0;
 return a[n - 1] + total(a, n - 1);
}
void check(struct Student *s, int marks[][2], int i) {
 int t = total(marks[i], 2);
 s[i].flag = 0;
 if (t >= 120 && s[i].income <= 200000)
 s[i].flag |= ELIGIBLE;
 if (t >= 170)
 s[i].flag |= MERIT;
}
int main() {
 struct Student *s;
 union Contact contact[2];
 int marks[2][2], totals[2], i;
 FILE *fp;
 s = (struct Student *)calloc(2, sizeof(struct Student));
 if (s == NULL) {
 printf("Memory allocation failed!\n");
 return 1;
 }
 for (i = 0; i < 2; i++) {
 printf("\nStudent %d\n", i + 1);
 printf("Name (one word): ");
 scanf("%29s", s[i].name);
 printf("Student Category: ");
 scanf("%19s", s[i].category);
 printf("Enter two subject marks: ");
 scanf("%d%d", &marks[i][0], &marks[i][1]);
 printf("Family income: ");
 scanf("%d", &s[i].income);
 printf("Phone number: ");
 scanf("%lld", &contact[i].phone);
 totals[i] = total(marks[i], 2);
 check(s, marks, i);
 }
 fp = fopen("students.txt", "w");
 if (fp == NULL) {
 printf("\nFile could not be opened!\n");
 free(s);
 return 1;
 }
 printf("\n--- SCHOLARSHIP RESULT ---\n");
 for (i = 0; i < 2; i++) {
 printf("\nName: %s", s[i].name);
 printf("\nStudent Category: %s", s[i].category);
 printf("\nName length: %lu",
 (unsigned long)strlen(s[i].name));
 printf("\nTotal marks: %d", totals[i]);
 printf("\nPhone number: %lld", contact[i].phone);
 if (strcmp(s[i].category, "Engineering") == 0)
 printf("\nEngineering Student");
 if (s[i].flag & ELIGIBLE) {
 printf("\nEligible");
 if (s[i].flag & MERIT)
 printf("\nSample Amount: Rs.10000\n");
 else
 printf("\nSample Amount: Rs.5000\n");
 } else {
 printf("\nNot Eligible\n");
 }
 fprintf(fp, "%s %s %d %lld\n",
 s[i].name, s[i].category, totals[i],
 contact[i].phone);
 }
 fclose(fp);
 free(s);
 return 0;
}