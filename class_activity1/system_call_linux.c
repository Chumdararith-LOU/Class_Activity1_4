#include <unistd.h>
#include <string.h>

int main()
{
    const char *message = "Hello, Linux System Call!\n";

    // System call: write(file_descriptor, buffer, count)
    // 1 represents STDOUT (Standard Output)
    write(1, message, strlen(message));

    return 0;
}
