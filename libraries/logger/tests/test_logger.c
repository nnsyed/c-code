#include "logger.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *f = fopen("build/test_log.txt", "w+");
    assert(f != NULL);

    log_set_output(f);
    log_msg(LOG_INFO, "server started on port %d", 8080);
    log_msg(LOG_WARN, "low disk space");
    log_msg(LOG_ERROR, "connection failed");

    rewind(f);

    char line[256];

    assert(fgets(line, sizeof(line), f) != NULL);
    assert(strstr(line, "[INFO ] server started on port 8080") != NULL);

    assert(fgets(line, sizeof(line), f) != NULL);
    assert(strstr(line, "[WARN ] low disk space") != NULL);

    assert(fgets(line, sizeof(line), f) != NULL);
    assert(strstr(line, "[ERROR] connection failed") != NULL);

    assert(fgets(line, sizeof(line), f) == NULL);

    fclose(f);
    log_set_output(NULL);

    puts("logger: PASS");
    return 0;
}

