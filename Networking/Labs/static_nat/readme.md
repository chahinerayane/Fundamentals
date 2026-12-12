# Static NAT Configuration — CCNA Lab

## Overview

This lab demonstrates **Static NAT (Network Address Translation)** using Cisco routers in Packet Tracer.

Static NAT creates a permanent one-to-one mapping between private inside-local IP addresses and inside-global IP addresses.

The objective is to allow internal devices to communicate with an external network using their corresponding global IP addresses.

## Topology

![Static NAT Topology](images/topology.png)

### Network Addressing

| Device | Interface | IP Address | Network |
|---|---|---|---|
| PC0 | NIC | 192.168.1.1/24 | Inside Local |
| PC1 | NIC | 192.168.1.2/24 | Inside Local |
| PC2 | NIC | 192.168.1.3/24 | Inside Local |
| PC3 | NIC | 192.168.1.4/24 | Inside Local |
| Router0 | G0/0 | 192.168.1.254/24 | Inside |
| Router0 | G0/1 | 10.0.1.1/30 | Outside |
| Router1 | G0/0 | 10.0.1.2/30 | Outside |
| Router1 | G0/1 | 172.16.10.254/24 | Server Network |
| Server0 | NIC | 172.16.10.10/24 | External Network |

### Static NAT Mapping

Each internal PC has a permanent one-to-one address mapping.

| Inside Local | Inside Global |
|---|---|
| 192.168.1.1 | 100.0.0.1 |
| 192.168.1.2 | 100.0.0.2 |
| 192.168.1.3 | 100.0.0.3 |
| 192.168.1.4 | 100.0.0.4 |

## Configuration

### 1. Router0 — Interface Configuration

Configure the internal and external interfaces and identify their NAT roles.

```cisco
interface GigabitEthernet0/0
 ip address 192.168.1.254 255.255.255.0
 ip nat inside
 no shutdown

interface GigabitEthernet0/1
 ip address 10.0.1.1 255.255.255.252
 ip nat outside
 no shutdown
```

### 2. Router0 — Static NAT Configuration

Create permanent one-to-one mappings for the four internal PCs.

```cisco
ip nat inside source static 192.168.1.1 100.0.0.1
ip nat inside source static 192.168.1.2 100.0.0.2
ip nat inside source static 192.168.1.3 100.0.0.3
ip nat inside source static 192.168.1.4 100.0.0.4
```

### 3. Router0 — Default Route

Forward traffic destined for external networks to Router1.

```cisco
ip route 0.0.0.0 0.0.0.0 10.0.1.2
```

### 4. Router1 — Interface Configuration

```cisco
interface GigabitEthernet0/0
 ip address 10.0.1.2 255.255.255.252
 no shutdown

interface GigabitEthernet0/1
 ip address 172.16.10.254 255.255.255.0
 no shutdown
```

### 5. Router1 — Default Route

Forward traffic destined for other networks back to Router0.

```cisco
ip route 0.0.0.0 0.0.0.0 10.0.1.1
```

## Packet Tracer — NAT Translation in Action

The following simulation demonstrates how Router0 translates the source IP address of an internal PC before forwarding the packet to the external network.

![Static NAT Packet Translation](images/static-nat-translation.png)

### Before NAT — In Layers

- Source IP: `192.168.1.2`
- Destination IP: `172.16.10.10`
- ICMP Type: `8` (Echo Request)

### After NAT — Out Layers

- Source IP: `100.0.0.2`
- Destination IP: `172.16.10.10`
- ICMP Type: `8` (Echo Request)

**Observation:**

Router0 replaces the inside-local source address (`192.168.1.2`) with its corresponding inside-global address (`100.0.0.2`).

The destination IP address and ICMP message remain unchanged.

This demonstrates how Static NAT translates packet addresses during communication between the inside and outside networks.

## Verification Commands

### Check Interface Status

```cisco
show ip interface brief
```

### Check NAT Translations

```cisco
show ip nat translations
```

### Check NAT Statistics

```cisco
show ip nat statistics
```

### Check Routing Table

```cisco
show ip route
```

### Test Connectivity

From the internal PCs, test connectivity to the external server:

```bash
ping 172.16.10.10
```

Save the configuration:

```cisco
write memory
```

## Key Concepts

| Term | Description |
|---|---|
| Inside Local | The private IP address assigned to an internal device. |
| Inside Global | The address representing an internal device to the outside network. |
| Inside Interface | The router interface connected to the internal network. |
| Outside Interface | The router interface connected to the external network. |
| Static NAT | A permanent one-to-one mapping between inside-local and inside-global addresses. |

## What I Learned

- Understanding Static NAT and its purpose.
- Configuring permanent one-to-one address translations.
- Differentiating between inside-local and inside-global addresses.
- Identifying inside and outside NAT interfaces.
- Configuring default routes between routers.
- Understanding how NAT modifies packet source addresses.
- Verifying NAT translations and statistics.
- Observing packet transformations using Packet Tracer Simulation Mode.

---

**Lab Focus:** CCNA — Network Address Translation (NAT)  
**Platform:** Cisco Packet Tracer  
**NAT Type:** Static NAT (One-to-One)