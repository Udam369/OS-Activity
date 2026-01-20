#include <unistd.h>     // read(), write(), close()
#include <fcntl.h>      // open()
#include <sys/types.h>  // data types
#include <sys/stat.h>   // file permissions
#include <stdio.h>      // perror()
#include <stdlib.h>     // exit()

#define BUFFER_SIZE 1024

int main() {
    int src_fd, dest_fd;
    ssize_t bytes_read;
    char buffer[BUFFER_SIZE];

    /* Open source file: result.txt */
    src_fd = open("result.txt", O_RDONLY);
    if (src_fd < 0) {
        perror("Error opening result.txt");
        exit(1);
    }

    /* Create/Open destination file: copyresult.txt */
    dest_fd = open("copyresult.txt",
                   O_WRONLY | O_CREAT | O_TRUNC,
                   0644);
    if (dest_fd < 0) {
        perror("Error opening copyresult.txt");
        close(src_fd);
        exit(1);
    }

    /* Copy contents using read() and write() */
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(dest_fd, buffer, bytes_read) != bytes_read) {
            perror("Write error");
            close(src_fd);
            close(dest_fd);
            exit(1);
        }
    }

    if (bytes_read < 0) {
        perror("Read error");
    }

    /* Close files */
    close(src_fd);
    close(dest_fd);

    printf("File copied successfully using system calls.\n");
    return 0;
}
