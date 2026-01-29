#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <stdbool.h>

/*
Eth / IPv4 / UDP

+-------------------------------------------------------------------------+
| Ethernet II Header (14 bytes)                                           |
+-----------------------------+-----------------------------+-------------+
| Destination MAC (6 bytes)   |    Source MAC (6 bytes)     | EtherType   |
|                             |                             | (2 bytes)   |
|                             |                             | [0x0800=IPv4]
+-----------------------------+-----------------------------+-------------+
| IPv4 Header (20 bytes, no options)                                      |
+----------+----------+-------------------+-------------------------------+
| Ver/IHL  | DSCP/ECN |  Total Length (2B)|  Identification (2B)          |
| (4 bits) | (4 bits) |                   |                               |
+----------+----------+-------------------+-------------------------------+
| Flags/   |  TTL     |  Protocol (1B)    |  Header Checksum (2B)         |
| Frag (2B)|  (1B)    |  [17=UDP]         |                               |
+----------+----------+-------------------+-------------------------------+
| Source IP Address (4 bytes)                                             |
+-------------------------------------------------------------------------+
| Destination IP Address (4 bytes)                                        |
+-------------------------------------------------------------------------+
| UDP Header (8 bytes)                                                    |
+-----------------------------+-------------------------------------------+
|    Source Port (2 bytes)    |    Destination Port (2 bytes)             |
+-----------------------------+-------------------------------------------+
|    Length (2 bytes)         |    Checksum (2 bytes)                     |
+-----------------------------+-------------------------------------------+
|                                                                         |
|                        Payload / Data                                   |
|                      (Variable Length)                                  |
|                                                                         |
+-------------------------------------------------------------------------+
*/


struct my_eth {
	uint8_t dest_mac[6];
	uint8_t src_mac[6];
	uint16_t eth_type;
} __attribute__((packed));

struct my_ipv4 {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
	uint8_t ihl : 4;
	uint8_t ver : 4;
#else
	uint8_t ver : 4;
	uint8_t ihl : 4;
#endif
	uint8_t dscp_ecn;
	uint16_t total_length;
	uint16_t identification;
	uint16_t flags_frag_offset;
	uint8_t  ttl;
	uint8_t  protocol;
	uint16_t header_checksum;
	uint32_t src_ip;
	uint32_t dest_ip;
} __attribute__((packed));

struct my_udp {
	uint16_t src_port;
	uint16_t dest_port;
	uint16_t length;
	uint16_t checksum;
} __attribute__((packed));

const uint8_t raw_pkt[] = {
0xD4, 0x76, 0xA0, 0x01, 0x02, 0x03, 0xD4, 0x76,
0xA0, 0x03, 0x02, 0x01, 0x08, 0x00, 0x45, 0x00,
0x00, 0x26, 0x00, 0x01, 0x00, 0x00, 0x40, 0x11,
0x42, 0x7B, 0x0A, 0x14, 0x1E, 0x28, 0x08, 0x08,
0x08, 0x08, 0x30, 0x39, 0x00, 0x35, 0x00, 0x12,
0xD9, 0xD9, 0x6D, 0x79, 0x20, 0x70, 0x61, 0x79, 
0x6C, 0x6F, 0x61, 0x64
};

// bool is_little_endian(void) {
// 	uint16_t x = 0xAABB;
// 	uint8_t* ptr = (uint8_t*)&x;
// 	if (*ptr == 0xBB) {
// 		printf("This is littleEndian\n");
// 		return true;
// 	}
// }

int main(void) {

//save and print
struct my_eth* eth_hdr = (struct my_eth*)raw_pkt;
//int swap;

printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
			eth_hdr->dest_mac[0], eth_hdr->dest_mac[1], eth_hdr->dest_mac[2],
			eth_hdr->dest_mac[3], eth_hdr->dest_mac[4], eth_hdr->dest_mac[5]);
printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
			eth_hdr->src_mac[0], eth_hdr->src_mac[1], eth_hdr->src_mac[2],
			eth_hdr->src_mac[3], eth_hdr->src_mac[4], eth_hdr->src_mac[5]);
printf("EtherType: 0x%04x\n", ntohs(eth_hdr->eth_type));
struct my_ipv4* ip_hdr = (struct my_ipv4*)(raw_pkt + sizeof(struct my_eth));
// if (is_little_endian() == 1) {
// 	swap = ip_hdr->ver;
// 	ip_hdr->ver = ip_hdr->ihl;
// 	ip_hdr->ihl = swap;
// }
printf("version: %d\n", ip_hdr->ver);
printf("Source IP: %d.%d.%d.%d\n", 
			(ip_hdr->src_ip) & 0xFF,
			(ip_hdr->src_ip >> 8) & 0xFF,
			(ip_hdr->src_ip >> 16) & 0xFF,
			(ip_hdr->src_ip >> 24) & 0xFF);

printf("Destination IP: %d.%d.%d.%d\n", 
			(ip_hdr->dest_ip) & 0xFF,
			(ip_hdr->dest_ip >> 8) & 0xFF,
			(ip_hdr->dest_ip >> 16) & 0xFF,
			(ip_hdr->dest_ip >> 24) & 0xFF);

struct my_udp* udp_hdr = (struct my_udp*)(raw_pkt + sizeof(struct my_eth) + sizeof(struct my_ipv4));
printf("UDP Source Port: %d\n", ntohs(udp_hdr->src_port));
printf("UDP Destination Port: %d\n", ntohs(udp_hdr->dest_port));
//packet size

//dst MAC
//src MAC

//src IP
//dst IP

//UPD src port
//UPD dst port


return 0;
}