# Extended ACL Filtering Lab

## Overview

This lab focuses on configuring extended ACLs to control communication between different networks. Restrictions are applied to specific hosts and services while allowing other traffic.

## Topology

![Topology](images/topology.png)

## IP Addressing

| Device | Interface | IP Address |
|---|---|---|
| R1 | G0/0 | 203.0.113.1/30 |
| R1 | G0/1 | 192.168.1.254/24 |
| R1 | G0/2 | 192.168.2.254/24 |
| R2 | G0/0 | 203.0.113.2/30 |
| R2 | G0/1 | 192.168.3.254/24 |
| PC0 | NIC | 192.168.1.1/24 |
| PC1 | NIC | 192.168.1.2/24 |
| PC2 | NIC | 192.168.2.1/24 |
| PC3 | NIC | 192.168.2.2/24 |
| Server0 | NIC | 192.168.3.1/24 |
| Server1 | NIC | 192.168.3.2/24 |

## Cable Connections

| Connection | Cable | Why |
|---|---|---|
| PCs to switches | Copper straight-through | Connect end devices to switches |
| Servers to Switch2 | Copper straight-through | Connect servers to the LAN |
| Switches to routers | Copper straight-through | Connect LANs to their gateways |
| R1 to R2 | Copper crossover | Connect router Ethernet interfaces |

## ACL Requirements

| Source | Destination | Restriction |
|---|---|---|
| 192.168.2.0/24 | PC0 (192.168.1.1) | Block all IP traffic |
| 192.168.1.0/24 | Server0 (192.168.3.1) | Block UDP DNS |
| 192.168.2.0/24 | Server1 (192.168.3.2) | Block HTTP, HTTPS and UDP DNS |
| 192.168.1.0/24 | Server1 (192.168.3.2) | Block HTTP, HTTPS and UDP DNS |

## R1 Configuration

### Blocking Employee Access to PC0

```cisco
ip access-list extended COMMUNICATION_WITH_192.168.1.0
 deny ip 192.168.2.0 0.0.0.255 host 192.168.1.1
 permit ip any any
```

Applied inbound on G0/2:

```cisco
interface g0/2
 ip access-group COMMUNICATION_WITH_192.168.1.0 in
```

### Blocking DNS Access from IT to Server0

```cisco
ip access-list extended SERVER_0_DNS
 deny udp 192.168.1.0 0.0.0.255 host 192.168.3.1 eq domain
 permit ip any any
```

Applied inbound on G0/1:

```cisco
interface g0/1
 ip access-group SERVER_0_DNS in
```

## R2 Configuration

### Blocking HTTP, HTTPS and DNS Access to Server1

```cisco
ip access-list extended HTTP_HTTPS
 deny tcp 192.168.2.0 0.0.0.255 host 192.168.3.2 eq www
 deny udp 192.168.2.0 0.0.0.255 host 192.168.3.2 eq domain
 deny tcp 192.168.2.0 0.0.0.255 host 192.168.3.2 eq 443
 deny tcp 192.168.1.0 0.0.0.255 host 192.168.3.2 eq 443
 deny tcp 192.168.1.0 0.0.0.255 host 192.168.3.2 eq www
 deny udp 192.168.1.0 0.0.0.255 host 192.168.3.2 eq domain
 permit ip any any
```

Applied inbound on G0/0:

```cisco
interface g0/0
 ip access-group HTTP_HTTPS in
```

## Static Routing

### R1

```cisco
ip route 192.168.3.0 255.255.255.0 203.0.113.2
```

### R2

```cisco
ip route 192.168.2.0 255.255.255.0 203.0.113.1
ip route 192.168.1.0 255.255.255.0 203.0.113.1
```

## Verification

```cisco
show ip access-lists
show ip interface
show ip route
```

### Testing

- Employee PCs cannot reach PC0.
- IT PCs cannot use UDP DNS to Server0.
- Employee PCs cannot access HTTP, HTTPS or UDP DNS on Server1.
- IT PCs cannot access HTTP, HTTPS or UDP DNS on Server1.
- Other IP traffic remains allowed through the R2 ACL.

## Key Concepts

- Extended ACLs
- Source and destination filtering
- TCP and UDP filtering
- Port numbers and service names
- Inbound ACL placement
- Wildcard masks
- Implicit deny
- Static routing
- Network access control
