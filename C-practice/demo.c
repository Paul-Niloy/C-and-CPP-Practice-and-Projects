#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    int time[n], pos[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &time[i]);
        pos[i] = i + 1;  
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (time[j] < time[i]) {
                int t = time[i];
                time[i] = time[j];
                time[j] = t;

                int p = pos[i];
                pos[i] = pos[j];
                pos[j] = p;
            }
        }
    }

    printf("%d %d %d\n", pos[0], pos[1], pos[2]);

    return 0;
}
