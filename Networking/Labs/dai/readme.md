# DHCP Snooping & Dynamic ARP Inspection (DAI)

## Overview

This lab demonstrates two important Layer 2 security mechanisms used to protect a switched network against DHCP-based attacks and ARP spoofing.

The lab uses DHCP Snooping to filter unauthorized DHCP messages and build a DHCP binding table. Dynamic ARP Inspection uses these bindings to validate ARP packets and prevent ARP spoofing attacks.

## Topology

![DHCP Snooping and DAI Topology](images/topology.png)

### Network Information

| Device | Role | Configuration |
|---|---|---|
| Router1 | DHCP Server / Default Gateway | `192.168.1.254/24` |
| Switch1 | Distribution Switch | DHCP Snooping + DAI |
| Switch0 | Access Switch | DHCP Snooping + DAI |
| PC0 | DHCP Client | DHCP |
| PC1 | DHCP Client | DHCP |
| PC2 | DHCP Client | DHCP |

**Network:** `192.168.1.0/24`  
**Default Gateway:** `192.168.1.254`

## 1. DHCP Server Configuration

Router1 provides DHCP services for the network.

- Excluded addresses: `192.168.1.1 - 192.168.1.10`
- DHCP Pool: `LAB`
- Network: `192.168.1.0/24`
- Default Gateway: `192.168.1.254`

## 2. DHCP Snooping

DHCP Snooping protects the network against rogue DHCP servers.

It classifies switch ports into two categories:

- **Trusted Ports:** Allow DHCP server messages.
- **Untrusted Ports:** Block unauthorized DHCP server messages.

Configuration applied on both switches:

```cisco
ip dhcp snooping
ip dhcp snooping vlan 1
no ip dhcp snooping information option
```

Trusted uplink ports were configured according to the topology.

## 3. Dynamic ARP Inspection (DAI)

DAI protects the network against ARP spoofing by validating ARP packets using the DHCP Snooping binding database.

Configuration:

```cisco
ip arp inspection vlan 1
```

On Switch0, additional ARP validation was enabled:

```cisco
ip arp inspection validate src-mac dst-mac ip
```

Trusted interfaces were configured to allow legitimate ARP traffic between network devices.

## 4. Trusted Interfaces

| Switch | Interface | DHCP Snooping | DAI |
|---|---|---|---|
| Switch1 | Fa0/1 | Untrusted | Trusted |
| Switch1 | Fa0/2 | Trusted | Trusted |
| Switch0 | Fa0/4 | Trusted | Trusted |
| Other access ports | — | Untrusted | Untrusted |

## 5. Verification Commands

### DHCP Snooping

```cisco
show ip dhcp snooping
show ip dhcp snooping binding
```

### Dynamic ARP Inspection

```cisco
show ip arp inspection
show ip arp inspection interfaces
```

### Connectivity

```cisco
show ip interface brief
show mac address-table
```

## Key Concepts Learned

- DHCP Snooping
- Trusted and untrusted switch ports
- Rogue DHCP server protection
- DHCP binding database
- Dynamic ARP Inspection (DAI)
- ARP spoofing prevention
- ARP packet validation
- Layer 2 network security

## Lab Environment

- Cisco Packet Tracer
- Cisco 2911 Router
- Cisco 2960 Switches
- DHCP Clients