#include <stdio.h>
#include <string.h>
#define MAX 30
#define NAME_LEN 20

int main(void) {
    char names[MAX][NAME_LEN];
    int scores[MAX];
    int n = 0;

    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Cannot open students.txt\n");
        return 1;
    }
    while (n < MAX && fscanf(fp, "%19s %d", names[n], &scores[n]) == 2)
        n++;
    fclose(fp);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (scores[j] < scores[j + 1]) {
                int t = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = t;
                char tmp[NAME_LEN];
                strcpy(tmp, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tmp);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        double rank = (double)(i + 1) / n;
        char grade = (rank <= 0.3) ? 'A' : (rank <= 0.7) ? 'B' : 'C';
        printf("%-10s %c %d\n", names[i], grade, scores[i]);
    }
    return 0;
}
