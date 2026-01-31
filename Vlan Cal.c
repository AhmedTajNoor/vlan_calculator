
#include <string.h>


void ip_to_int(char *ip_str, int ip[4]) {
    sscanf(ip_str, "%d.%d.%d.%d", &ip[0], &ip[1], &ip[2], &ip[3]);
}


void int_to_ip(int ip[4], char *ip_str) {
    sprintf(ip_str, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

int next_power_of_2(int n) {
    int power = 0;
    while ((1 << power) < n) {
        power++;
    }
    return power;
}

int total_hosts(int host_count) {
    return (1 << next_power_of_2(host_count + 2));
}


void increment_ip(int ip[4], int increment) {
    ip[3] += increment;
    for (int i = 3; i > 0; i--) {
        if (ip[i] >= 256) {
            ip[i] -= 256;
            ip[i-1]++;
        }
    }
}

void print_network_details(int network_id, int network_ip[4], int subnet_mask, int total_hosts) {
    char ip_str[16];
    int first_ip[4], last_ip[4], broadcast_ip[4], gateway_ip[4];

    memcpy(first_ip, network_ip, 4 * sizeof(int));
    memcpy(last_ip, network_ip, 4 * sizeof(int));
    memcpy(broadcast_ip, network_ip, 4 * sizeof(int));
    memcpy(gateway_ip, network_ip, 4 * sizeof(int));


    increment_ip(first_ip, 1);


    increment_ip(last_ip, total_hosts - 2);


    increment_ip(broadcast_ip, total_hosts - 1);


    memcpy(gateway_ip, first_ip, 4 * sizeof(int));

    printf("Network %d details:\n", network_id);
    int_to_ip(network_ip, ip_str);
    printf("  Network Address: %s/%d\n", ip_str, subnet_mask);
    int_to_ip(first_ip, ip_str);
    printf("  First Assignable IP: %s\n", ip_str);
    int_to_ip(last_ip, ip_str);
    printf("  Last Assignable IP: %s\n", ip_str);
    int_to_ip(broadcast_ip, ip_str);
    printf("  Broadcast Address: %s\n", ip_str);
    int_to_ip(gateway_ip, ip_str);
    printf("  Gateway Address: %s\n\n", ip_str);
}

int main() {
    char ip_str[16];
    int ip[4], cidr, total_networks;

    printf("Enter IP address with CIDR (e.g., 43.20.22.0/24): ");
    scanf("%15s", ip_str);
    char *cidr_str = strchr(ip_str, '/');
    if (cidr_str != NULL) {
        *cidr_str = '\0';
        cidr = atoi(cidr_str + 1);
    }
    ip_to_int(ip_str, ip);

    printf("Enter the number of LAN/Networks: ");
    scanf("%d", &total_networks);

    int hosts[total_networks];
    for (int i = 0; i < total_networks; i++) {
        printf("Enter number of hosts for Network %d: ", i + 1);
        scanf("%d", &hosts[i]);
    }

    for (int i = 0; i < total_networks; i++) {
        int host_count = hosts[i];
        int total_host_count = total_hosts(host_count);
        int new_cidr = 32 - next_power_of_2(total_host_count);
        print_network_details(i + 1, ip, new_cidr, total_host_count);

        increment_ip(ip, total_host_count);
    }

    return 0;
}
