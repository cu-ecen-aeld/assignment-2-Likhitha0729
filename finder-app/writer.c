#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>

int main(int argc, char *argv[])
{
    FILE *file;
    const char *writefile;
    const char *writestr;

    openlog("writer", LOG_PID, LOG_USER);

    if (argc != 3)
    {
        syslog(LOG_ERR,
               "Invalid number of arguments. Expected a file path and a string.");
        fprintf(stderr, "Usage: %s <file> <string>\n", argv[0]);
        closelog();
        return EXIT_FAILURE;
    }

    writefile = argv[1];
    writestr = argv[2];

    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    file = fopen(writefile, "w");
    if (file == NULL)
    {
        syslog(LOG_ERR, "Could not open file %s for writing", writefile);
        perror("fopen");
        closelog();
        return EXIT_FAILURE;
    }

    if (fprintf(file, "%s", writestr) < 0)
    {
        syslog(LOG_ERR, "Could not write string to file %s", writefile);
        perror("fprintf");
        fclose(file);
        closelog();
        return EXIT_FAILURE;
    }

    if (fclose(file) != 0)
    {
        syslog(LOG_ERR, "Could not close file %s", writefile);
        perror("fclose");
        closelog();
        return EXIT_FAILURE;
    }

    closelog();
    return EXIT_SUCCESS;
}
