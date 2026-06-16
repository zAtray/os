#include <stdio.h>
#include <string.h>

// CPU信息
void get_cpu() {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    char line[256];

    while (fgets(line, sizeof(line), fp)) {

        if (strncmp(line, "model name", 10) == 0) {

            printf("CPU型号：%s", strchr(line, ':') + 2);

            break;
        }
    }

    fclose(fp);
}

// 内核版本
void get_kernel() {

    FILE *fp = fopen("/proc/version", "r");

    char buf[512];

    fgets(buf, sizeof(buf), fp);

    char *token = strtok(buf, " ");

    int count = 0;

    while (token != NULL) {

        count++;

        if (count == 3) {

            printf("内核版本：%s\n", token);

            break;
        }

        token = strtok(NULL, " ");
    }

    fclose(fp);
}

// 系统运行时间
void get_uptime() {

    FILE *fp = fopen("/proc/uptime", "r");

    double uptime;

    fscanf(fp, "%lf", &uptime);

    printf("系统运行时间：%.0f 秒\n", uptime);

    fclose(fp);
}

int main() {

    get_cpu();

    get_kernel();

    get_uptime();

    return 0;
}