#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
	int client_fd = -1;
	uint16_t port = htons(8080);
	uint32_t client_ip = htonl(2130706435);
	uint32_t server_ip = htonl(2130706433);
	struct sockaddr gate_client = {0};
	struct sockaddr gate_server = {0};

	client_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (client_fd == -1) {
		perror("socket client failed\n");
		return (1);
	}
	printf("client fd: %d\n", client_fd);
	gate_client.sa_family = AF_INET;
	memcpy(gate_client.sa_data, &port, 2);
	memcpy(gate_client.sa_data + 2, &client_ip, 4);
	if (bind(client_fd, &gate_client, sizeof(gate_client)) == -1) {
		perror("bind socket client failed\n");
		close(client_fd);
		return (1);
	}
	gate_server.sa_family = AF_INET;
	memcpy(gate_server.sa_data, &port, 2);
	memcpy(gate_server.sa_data + 2, &server_ip, 4);
	if (connect(client_fd, &gate_server, sizeof(gate_server)) == -1) {
		perror("connect to server failed\n");
		close(client_fd);
		return (1);
	}
	send(client_fd, "hello how are you im a client\n", 30, 0);
	getchar();
	close(client_fd);
	return (0);
}
