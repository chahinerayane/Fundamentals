# IPv6 Static Routing

A small dual-stack network using IPv6 static routes with link-local next-hop addresses to provide connectivity between multiple LANs.

## Topology

![Topology](images/topology.png)

## Addressing Table

| Device | Interface | IPv4 Address | IPv6 Address |
|---|---|---|---|
| Router0 | G0/0 | 192.168.1.1/24 | 2001:DB8:0:1::1/64 |
| Router0 | G0/1 | - | Link-local |
| Router0 | G0/2 | 192.168.3.1/24 | 2001:DB8:0:3::1/64 |
| R3 | G0/0 | - | Link-local |
| R3 | G0/1 | 192.168.4.1/24 | 2001:DB8:4::/64 (EUI-64) |

## Cable Connections

| Devices | Cable | Why |
|---|---|---|
| Router0 - PC0 | Copper | Connects PC0 to the yellow LAN |
| Router0 - PC1 | Copper | Connects PC1 to the green LAN |
| Router0 - R3 | Copper | Connects both routers |
| R3 - PC2 | Copper | Connects PC2 to the orange LAN |

## Configuration

### Router0

```cisco
ipv6 unicast-routing

interface g0/0
 ip address 192.168.1.1 255.255.255.0
 ipv6 address 2001:DB8:0:1::1/64
 ipv6 enable

interface g0/1
 ipv6 enable

interface g0/2
 ip address 192.168.3.1 255.255.255.0
 ipv6 address 2001:DB8:0:3::1/64

ipv6 route 2001:DB8:4::/64 g0/1 FE80::202:16FF:FEB5:2D01
```

### R3

```cisco
ipv6 unicast-routing

interface g0/0
 ipv6 enable

interface g0/1
 ip address 192.168.4.1 255.255.255.0
 ipv6 address 2001:DB8:4::/64 eui-64

ipv6 route 2001:DB8:0:1::/64 g0/0 FE80::2E0:F7FF:FE14:9902
ipv6 route 2001:DB8:0:3::/64 g0/0 FE80::2E0:F7FF:FE14:9902
```

## Key Commands

| Command | Purpose |
|---|---|
| `ipv6 unicast-routing` | Enables IPv6 packet forwarding |
| `ipv6 enable` | Enables IPv6 on an interface and generates a link-local address |
| `ipv6 address ... eui-64` | Assigns an IPv6 address using EUI-64 |
| `ipv6 route` | Configures a static IPv6 route |
| `show ipv6 route` | Displays the IPv6 routing table |
| `show ipv6 interface brief` | Displays IPv6 interface information |
| `show ipv6 neighbors` | Displays the IPv6 neighbor table |

## Verification

- Verified IPv6 interface configuration.
- Configured static routes using exit interfaces and link-local next-hop addresses.
- Tested connectivity between hosts on different LANs.

