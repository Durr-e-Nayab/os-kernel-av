#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

void test_open(const char *label, const char *path) {
    int fd = open(path, O_RDONLY);
    printf("[%s]\n  Path   : %s\n", label, path);
    if (fd < 0) {
        printf("  Result : BLOCKED! (errno = %d -> %s)\n\n", errno, strerror(errno));
    } else {
        char buf[64] = {0};
        read(fd, buf, sizeof(buf) - 1);
        printf("  Result : ALLOWED! Content: \"%s\"\n\n", buf);
        close(fd);
    }
}

int main(void) {
    printf("\n====================================================\n");
    printf("   KERNEL-LEVEL ANTIVIRUS (VFS) LIVE TEST SUITE     \n");
    printf("====================================================\n\n");
    test_open("TC-1A: Blocked Global Extension (.virus)", "/tmp/sample.virus");
    test_open("TC-1B: Blocked User-Dir Extension (.txt)", "/tmp/notes.txt");
    test_open("TC-2 : Malware Signature Payload",         "/tmp/report.log");
    test_open("TC-3 : Clean User File",                   "/tmp/clean.log");
    test_open("TC-4 : System /etc/*.txt File",            "/etc/system.txt");
    return 0;
}
