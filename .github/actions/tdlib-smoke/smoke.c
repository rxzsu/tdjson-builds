#include <td/telegram/td_json_client.h>
#include <stdio.h>
#include <string.h>

int main(void) {
  void *client = td_json_client_create();
  const char *r = td_json_client_execute(
      client, "{\"@type\":\"getOption\",\"name\":\"version\"}");
  int ok = r != NULL &&
           strstr(r, "\"@type\":\"optionValueString\"") != NULL &&
           strstr(r, "\"@type\":\"error\"") == NULL;
  printf("tdjson smoke: %s\n", r ? r : "NULL");
  td_json_client_destroy(client);
  return ok ? 0 : 1;
}
