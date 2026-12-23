#include <fcntl.h>
#include <unistd.h>
#include <cstdio>

const int BUF_SIZE = 128;

int main() {
    int fd = open("/proc/uptime", O_RDONLY);
    if (fd == -1) {
        std::perror("open /proc/uptime failed");
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t n = read(fd, buf, BUF_SIZE - 1);
    if (n < 0) {
        std::perror("read /proc/uptime failed");
        close(fd);
        return 1;
    }
    buf[n] = '\0';
    close(fd);

    std::printf("Raw /proc/uptime: %s", buf);

    long long total_sec = 0;
    ssize_t i = 0;
    while (i < n && buf[i] >= '0' && buf[i] <= '9') {
        total_sec = total_sec * 10 + (buf[i] - '0');
        i++;
    }

    long long hours = total_sec / 3600;
    long long minutes = (total_sec % 3600) / 60;
    long long seconds = total_sec % 60;

    std::printf("Parsed uptime: %lldh %lldm %llds (%lld total seconds)\n",
                hours, minutes, seconds, total_sec);
    return 0;
}