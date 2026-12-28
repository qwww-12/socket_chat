#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void) {
	int server_fd = -1;
	uint16_t port = htons(8080);
	uint32_t ip = htonl(INADDR_LOOPBACK);
	struct sockaddr gate = {0};
	char rbuffer[1024];
	char wbuffer[1024];

	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	printf("server_fd: %d\n", server_fd);
	if (server_fd == -1) {
		perror("initialization of socket object failed\n");
		return (1);
	}
	gate.sa_family = AF_INET;
	memcpy(gate.sa_data, &port, sizeof(port));
	memcpy(gate.sa_data + sizeof(port), &ip, sizeof(ip));
	if (bind(server_fd, &gate, sizeof(gate)) == -1) {
		perror("set a gate of this server(ip, port) failed\n");
		close(server_fd);
		return (1);
	}
	if (listen(server_fd, 10) == -1) {
		perror("change state of server to listen failed\n");
		close(server_fd);
		return (1);
	}
	printf("Wating for a client...\n");
	while (1) {
		int client_fd = accept(server_fd, NULL, NULL);
		if (client_fd == -1) {
			perror("accept client failed\n");
			continue;
		}
		printf("new client: %d\n", client_fd);
		int bytes = recv(client_fd, rbuffer, sizeof(rbuffer), 0);
		if (bytes == -1) {
			perror("recv fail\n");
			continue;
		}
		write(1, rbuffer, bytes);
	}
	close(server_fd);
	return (0);
}
