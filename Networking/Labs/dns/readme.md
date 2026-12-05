# Internet Connectivity & DNS Resolution

## Overview

This lab focuses on connecting a local network to an external network using static routing and configuring DNS resolution.

The topology contains:
- One LAN with four PCs.
- One access switch (SW1).
- One edge router (R1).
- One INTERNET router connecting the LAN to external networks.
- One DNS server.
- One YouTube server.

The main objective is to allow LAN clients to reach external servers using IP addresses and domain names.

## Topology

![Network Topology](images/topology.png)

*Topology created in Cisco Packet Tracer.*

## IP Addressing

### LAN – 192.168.1.0/24

| Device | IP Address | Default Gateway |
|---|---|---|
| PC0 | 192.168.1.1/24 | 192.168.1.254 |
| PC1 | 192.168.1.2/24 | 192.168.1.254 |
| PC2 | 192.168.1.3/24 | 192.168.1.254 |
| PC3 | 192.168.1.4/24 | 192.168.1.254 |
| R1 G0/1 | 192.168.1.254/24 | — |

### External Networks

| Device | Interface | IP Address |
|---|---|---|
| R1 | G0/0 | 203.0.113.2/30 |
| INTERNET | G0/2 | 203.0.113.1/30 |
| INTERNET | G0/1 | 1.1.1.2/24 |
| DNS Server | — | 1.1.1.1/24 |
| INTERNET | G0/0 | 172.253.13.2/24 |
| YouTube Server | — | 172.253.13.1/24 |

## Cable Connections

| Connection | Cable Type | Reason |
|---|---|---|
| PC0–SW1 | Copper Straight-Through | PC to switch |
| PC1–SW1 | Copper Straight-Through | PC to switch |
| PC2–SW1 | Copper Straight-Through | PC to switch |
| PC3–SW1 | Copper Straight-Through | PC to switch |
| SW1–R1 | Copper Straight-Through | Switch to router |
| R1–INTERNET | Copper Cross-Over | Router to router |
| INTERNET–DNS Server | Copper Straight-Through | Router to server |
| INTERNET–YouTube Server | Copper Straight-Through | Router to server |

*Cable types describe the expected Ethernet connections; Packet Tracer's automatic connection option can also be used.*

## 1. Static Routing

### R1 – Default Route

R1 uses a default route to forward traffic toward the INTERNET router.

```cisco
ip route 0.0.0.0 0.0.0.0 203.0.113.1
```

### INTERNET – Return Route

The INTERNET router uses a static route to reach the internal LAN.

```cisco
ip route 192.168.1.0 255.255.255.0 203.0.113.2
```

This allows external networks to send return traffic toward the LAN.

## 2. DNS Configuration

The DNS server uses:

- IP Address: `1.1.1.1`
- Subnet Mask: `255.255.255.0`

An A record is configured:

| Name | Type | Address |
|---|---|---|
| youtube.com | A | 172.253.13.1 |

LAN clients use `1.1.1.1` as their DNS server.

### Router DNS Lookup

The INTERNET router does not need DNS lookup functionality to forward packets.

The following commands were removed:

```cisco
no ip domain-lookup
no ip name-server
```

`no ip domain-lookup` prevents the router from attempting DNS resolution when an unknown command is entered.

The `ip name-server` command configures a DNS server for name resolution initiated by the router itself. It is not required for normal packet forwarding.

## 3. Verification

### Routing

On R1:

```cisco
show ip route
show ip interface brief
ping 203.0.113.1
```

On INTERNET:

```cisco
show ip route
show ip interface brief
ping 203.0.113.2
ping 192.168.1.254
```

### DNS Resolution

On a PC:

```bash
nslookup youtube.com
```

Expected result:

```text
Server:  [1.1.1.1]
Name:    youtube.com
Address: 172.253.13.1
```

### Connectivity

```bash
ping 192.168.1.254
ping 203.0.113.1
ping 1.1.1.1
ping 172.253.13.1
ping youtube.com
tracert youtube.com
```

## Key Concepts

- Static Routing
- Default Routes
- Return Routes
- DNS and A Records
- DNS Name Resolution
- End-to-End Connectivity
- Router DNS Lookup

## Conclusion

This lab demonstrates how static routing and DNS work together to provide connectivity between an internal LAN and external networks.

It also demonstrates the difference between resolving a domain name and actually reaching its destination.