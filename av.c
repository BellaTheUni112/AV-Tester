#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int result;
    int hasCurl = 0;
    int hasWget = 0;

    printf("this will test your av by downloading the eicar test file.\n");

#ifdef _WIN32
    system("timeout /t 3 >nul");
#else
    system("sleep 3");
#endif

    printf("testing connection to server\n");
    printf("please wait...\n");

#ifdef _WIN32
    result = system("ping -n 1 turkey112.online >nul 2>&1");
#else
    result = system("ping -c 1 turkey112.online >/dev/null 2>&1");
#endif

    if (result != 0) {
        printf("cannot reach turkey112.online\n");
        return 1;
    }

    printf("checking for curl\n");

#ifdef _WIN32
    result = system("where curl >nul 2>&1");
#else
    result = system("which curl >/dev/null 2>&1");
#endif

    if (result == 0) {
        hasCurl = 1;
    } else {
        printf("you may not have curl\n");
    }

    printf("checking for wget\n");

#ifdef _WIN32
    result = system("where wget >nul 2>&1");
#else
    result = system("which wget >/dev/null 2>&1");
#endif

    if (result == 0) {
        hasWget = 1;
    } else {
        printf("you may not have wget\n");
    }

    if (!hasWget && hasCurl) {
        result = system(
            "curl -f -o eicar.txt "
            "https://turkey112.online/files/eicar.txt"
        );

        if (result != 0) {
            printf("download failed\n");
            return 1;
        }
    }

    if (hasWget && !hasCurl) {
        result = system(
            "wget -O eicar.txt "
            "https://turkey112.online/files/eicar.txt"
        );

        if (result != 0) {
            printf("download failed\n");
            return 1;
        }
    }

    if (hasWget && hasCurl) {
        result = system(
            "curl -f -o eicar.txt "
            "https://turkey112.online/files/eicar.txt"
        );

        if (result != 0) {
            printf("download failed\n");
            return 1;
        }
    }

    if (!hasWget && !hasCurl) {
        printf("you do not have curl or wget. script cannot continue.\n");
        return 1;
    }

    printf("download complete\n");
    return 0;
}