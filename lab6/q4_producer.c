#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    int fifo_fd, file_fd;
    char count_char;
    int count;

    mkfifo("/tmp/shelf_fifo", 0666);
    file_fd = open("/tmp/count.txt", O_CREAT | O_RDWR, 0666);
    write(file_fd, "5", 1);
    close(file_fd);
    printf("Producer: Starting with shelf count: 5\n");

    while (1) {
        file_fd = open("/tmp/count.txt", O_RDWR);
        read(file_fd, &count_char, 1);
        count = count_char - '0';

        if (count < 5) {
            count++;
            printf("Producer: Added 1 item. Current shelf count: %d\n", count);
        }

        count_char = count + '0';
        lseek(file_fd, 0, SEEK_SET);
        write(file_fd, &count_char, 1);
        close(file_fd);

        fifo_fd = open("/tmp/shelf_fifo", O_WRONLY);
        write(fifo_fd, "1", 1);
        close(fifo_fd);

        sleep(2);
    }
    return 0;
}
