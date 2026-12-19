/**
 * @file client_code.c
 * @author Robert Cromer
 * @brief Client code to see if the driver works
 * @version 0.1
 * @date 2026-12-18
 * 
 * @copyright Copyright (c) 2026
 * 
 */
//

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


char driver_file_name[] = "/dev/LED-GPIO-Driver";

int main(int argc, char *argv[])
{  
    int driver_file = open(driver_file_name, O_RDWR);

    if (driver_file < 0){
        perror("File opening failed\n");
        return 1;
    }

    if (argc == 2 && (strcmp(argv[1], "0") || strcmp(argv[1], "1"))){
        if(write(driver_file, argv[1], 1) != 1){
            perror("Error writing to driver");
            close(driver_file);
            return 1;
        }
    } else if (argc != 1) {
        fprintf(stderr, "usage: %s <0 or 1>\n", argv[0]);
        close(driver_file);
        return 1;
    }

    char buf[2];
    ssize_t n = pread(driver_file, buf, sizeof(buf), 0);

    if (n < 1){
        perror("Error reading driver file");
        close (driver_file);
        return 1;
    }

    printf("LED is %c\n", buf[0]);

    return 0;
}