#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 9090

const char* delete_file_1(const char* filename) {
    char resolved_base[PATH_MAX];
    char joined_path[PATH_MAX];
    char resolved_path[PATH_MAX];
    const char *basename;
    size_t base_len;

    /* Resolve the base directory to an absolute canonical path */
    if (realpath(".", resolved_base) == NULL) {
        return NULL;
    }

    /* Only allow a simple file name, not a path */
    basename = strrchr(filename, '/');
    if (basename) {
        basename++;
    } else {
        basename = filename;
    }

    if (basename[0] == '\0' || strcmp(basename, ".") == 0 || strcmp(basename, "..") == 0) {
        return NULL;
    }

    if (snprintf(joined_path, sizeof(joined_path), "%s/%s", resolved_base, basename) >= (int)sizeof(joined_path)) {
        return NULL;
    }

    if (realpath(joined_path, resolved_path) == NULL) {
        return NULL;
    }

    base_len = strlen(resolved_base);
    if (strncmp(resolved_path, resolved_base, base_len) != 0 || resolved_path[base_len] != '/') {
        return NULL;
    }

    remove(resolved_path);
    return NULL;
}

int main() {
  int server_fd, new_socket;
  struct sockaddr_in address;
  socklen_t addrlen = sizeof(address);
  char buffer[BUFFER_SIZE];

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);
  bind(server_fd, (struct sockaddr*)&address, sizeof(address));
  listen(server_fd, 3);

  new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
  read(new_socket, buffer, sizeof(buffer) - 1);
  buffer[strcspn(buffer, "\r\n")] = 0;
  delete_file_1(buffer);
  close(new_socket);
  close(server_fd);
  return 0;
}
