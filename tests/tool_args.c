/* From the repo root: cc -std=c11 tests/tool_args.c src/json.c src/config.c src/http.c -lssl -lcrypto -o test_args */
#include "../src/agent.c"
#include <assert.h>

int main(void) {
    agent_config_t cfg = {0};
    char *s = run_tool(&cfg, "grep",
        "{\"path\":\"src/agent.h\",\"pattern\":\"igor_agent_h\",\"ignorecase\":true,\"limit\":5}");
    assert(strstr(s, "ignored unknown argument \"ignorecase\""));
    assert(strstr(s, "ignored unknown argument \"limit\""));
    assert(strstr(s, "(0 matches)"));
    free(s);

    s = run_tool(&cfg, "grep",
        "{\"path\":\"src/agent.h\",\"pattern\":\"igor_agent_h\",\"ignore_case\":true}");
    assert(!strstr(s, "ignored unknown argument"));
    assert(strstr(s, "IGOR_AGENT_H"));
    free(s);

    s = run_tool(&cfg, "read_file", "{\"limit\":5}");
    assert(strcmp(s, "read_file: missing 'path'") == 0);
    free(s);
    return 0;
}
