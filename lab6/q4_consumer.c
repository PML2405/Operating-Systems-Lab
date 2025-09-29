#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    int fifo_fd, file_fd;
    char buffer[2];
    char count_char;
    int count;

    mkfifo("/tmp/shelf_fifo", 0666);
    printf("Consumer: Starting\n");

    while (1) {
        fifo_fd = open("/tmp/shelf_fifo", O_RDONLY);
        read(fifo_fd, buffer, 1);
        close(fifo_fd);

        file_fd = open("/tmp/count.txt", O_RDWR);
        read(file_fd, &count_char, 1);
        count = count_char - '0';

        if (count > 0) {
            count--;
            printf("Consumer: Removed 1 item. New shelf count: %d\n", count);
        } else {
            printf("Consumer: NO ITEMS AVAILABLE\n");
        }

        count_char = count + '0';
        lseek(file_fd, 0, SEEK_SET);
        write(file_fd, &count_char, 1);
        close(file_fd);

        sleep(3);
    }
    return 0;
}
