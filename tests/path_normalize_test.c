#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "cf_platform_path.h"

static void expect_ok(const char *input, const char *expected)
{
    char output[128];
    assert(cf_path_normalize(input, output, sizeof(output)) == 0);
    assert(strcmp(output, expected) == 0);
}

static void expect_bad(const char *input)
{
    char output[128] = "not-empty";
    assert(cf_path_normalize(input, output, sizeof(output)) == -1);
    assert(output[0] == '\0');
}

int main(void)
{
    char tiny[4];

    expect_ok("maps\\intro.bsp", "maps/intro.bsp");
    expect_ok("./sound//door.wav", "sound/door.wav");
    expect_ok("models\\weapons\\knife.mdl", "models/weapons/knife.mdl");
    expect_bad("../config.cfg");
    expect_bad("maps/../../config.cfg");
    expect_bad("/etc/passwd");
    expect_bad("\\rooted\\file");
    expect_bad("C:\\game\\file");
    expect_bad("");
    expect_bad(".");

    assert(cf_path_normalize("long/path", tiny, sizeof(tiny)) == -1);
    assert(tiny[0] == '\0');

    puts("path normalization tests: PASS");
    return 0;
}
