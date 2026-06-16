#include <stdio.h>
#include <string.h>
#include <time.h>

// CPU时间
void cpu_time() {

    FILE *fp = fopen("/proc/stat", "r");

    char label[16];

    long user, nice, system, idle;

    fscanf(fp, "%s %ld %ld %ld %ld",
           label, &user, &nice, &system, &idle);

    printf("用户态时间：%ld\n", user + nice);

    printf("系统态时间：%ld\n", system);

    printf("空闲时间：%ld\n", idle);

    fclose(fp);
}

// 磁盘IO
void disk_io() {

    FILE *fp = fopen("/proc/diskstats", "r");

    char line[256];

    long read_ios = 0, write_ios = 0;

    while (fgets(line, sizeof(line), fp)) {

        int major, minor;

        char name[32];

        long r_ios, w_ios;

        if (sscanf(line,
                   "%d %d %s %ld %*d %*d %*d %ld",
                   &major,
                   &minor,
                   name,
                   &r_ios,
                   &w_ios) == 5) {

            read_ios += r_ios;

            write_ios += w_ios;
        }
    }

    printf("磁盘读请求：%ld\n", read_ios);

    printf("磁盘写请求：%ld\n", write_ios);

    fclose(fp);
}

// 上下文切换
void context_switch() {

    FILE *fp = fopen("/proc/stat", "r");

    char key[32];

    long value;

    while (fscanf(fp, "%s %ld", key, &value) != EOF) {

        if (strcmp(key, "ctxt") == 0) {

            printf("上下文切换次数：%ld\n", value);

            break;
        }
    }

    fclose(fp);
}

// 系统启动时间
void boot_time() {

    FILE *fp = fopen("/proc/stat", "r");

    char key[32];

    long value;

    while (fscanf(fp, "%s %ld", key, &value) != EOF) {

        if (strcmp(key, "btime") == 0) {

            time_t t = value;

            printf("系统最后启动时间：%s", ctime(&t));

            break;
        }
    }

    fclose(fp);
}

// 进程数
void process_info() {

    FILE *fp = fopen("/proc/stat", "r");

    char key[32];

    long value;

    while (fscanf(fp, "%s %ld", key, &value) != EOF) {

        if (strcmp(key, "processes") == 0) {

            printf("系统创建的进程数：%ld\n", value);
        }
    }

    fclose(fp);
}

// 内存信息
void memory_info() {

    FILE *fp = fopen("/proc/meminfo", "r");

    char key[64];

    long value;

    char unit[16];

    long total = 0, avail = 0;

    while (fscanf(fp, "%s %ld %s",
                  key,
                  &value,
                  unit) != EOF) {

        if (strcmp(key, "MemTotal:") == 0)

            total = value;

        if (strcmp(key, "MemAvailable:") == 0)

            avail = value;
    }

    printf("内存总量：%ld kB\n", total);

    printf("当前可用内存：%ld kB\n", avail);

    fclose(fp);
}

// 平均负载
void load_avg() {

    FILE *fp = fopen("/proc/loadavg", "r");

    double l1, l5, l15;

    fscanf(fp, "%lf %lf %lf", &l1, &l5, &l15);

    printf("平均负载：%.2f %.2f %.2f\n",
           l1,
           l5,
           l15);

    fclose(fp);
}

int main() {
    cpu_time();

    disk_io();

    context_switch();

    boot_time();

    process_info();

    memory_info();

    load_avg();

    return 0;
}