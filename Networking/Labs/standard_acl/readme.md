# Standard ACL – Inter-LAN Access Control

## Overview

This lab demonstrates the use of Standard Access Control Lists (ACLs) to control traffic between multiple LANs connected through two routers.

The objective is to restrict access to specific networks based on source IP addresses.

## Topology

![Topology](images/topology.png)

## Network Addressing

| Network | Department | Gateway |
|---|---|---|
| 192.168.1.0/24 | IT | 192.168.1.254 |
| 192.168.2.0/24 | Employee | 192.168.2.254 |
| 192.168.3.0/24 | HR | 192.168.3.254 |
| 203.0.113.0/30 | Router Link | R1: 203.0.113.1 / R2: 203.0.113.2 |

### Host Addressing

| Host | IP Address | Network |
|---|---|---|
| PC0 | 192.168.1.1 | IT |
| PC1 | 192.168.1.2 | IT |
| PC2 | 192.168.2.1 | Employee |
| PC3 | 192.168.2.2 | Employee |
| PC4 | 192.168.3.1 | HR |
| PC5 | 192.168.3.2 | HR |

## Requirements

- Only PC0 (192.168.1.1) can access the HR network (192.168.3.0/24).
- Hosts from the Employee network (192.168.2.0/24) cannot access the IT network (192.168.1.0/24).

## Configuration

### R1 – Static Route and IT ACL

```cisco
ip route 192.168.3.0 255.255.255.0 203.0.113.2

ip access-list standard IT
 deny 192.168.2.0 0.0.0.255
 permit any

interface GigabitEthernet0/1
 ip access-group IT out
```

### R2 – Static Routes and HR ACL

```cisco
ip route 192.168.2.0 255.255.255.0 203.0.113.1
ip route 192.168.1.0 255.255.255.0 203.0.113.1

ip access-list standard HR
 permit host 192.168.1.1
 deny 192.168.0.0 0.0.255.255
 permit any

interface GigabitEthernet0/1
 ip access-group HR out
```

## ACL Explanation

### R1 – IT ACL

The ACL is applied outbound on G0/1, the interface connected to the IT network.

| ACL Statement | Purpose |
|---|---|
| `deny 192.168.2.0 0.0.0.255` | Denies traffic sourced from the Employee network |
| `permit any` | Allows all other sources |

### R2 – HR ACL

The ACL is applied outbound on G0/1, the interface connected to the HR network.

| ACL Statement | Purpose |
|---|---|
| `permit host 192.168.1.1` | Allows PC0 to access HR |
| `deny 192.168.0.0 0.0.255.255` | Denies the remaining sources within 192.168.0.0/16 |
| `permit any` | Allows all other sources |

Standard ACLs filter traffic based on the source IP address only.

## Verification

```cisco
show access-lists
show ip interface
show ip route
```

Test connectivity between PCs using `ping` to verify that the ACLs are enforcing the intended restrictions.

## Key Concepts

- Standard ACLs
- Wildcard masks
- ACL placement
- Inbound vs outbound direction
- Source-based traffic filtering
- Static routing
- Inter-LAN connectivity
- ACL verification
