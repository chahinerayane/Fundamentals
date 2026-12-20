# DHCP Snooping — CCNA Lab

## Overview

This lab demonstrates **DHCP Snooping**, a Layer 2 security feature used to protect a network against rogue DHCP servers.

DHCP Snooping allows switches to distinguish between trusted and untrusted interfaces. Trusted interfaces can receive DHCP server messages, while untrusted interfaces prevent unauthorized DHCP server responses.

## Topology

![DHCP Snooping Topology](images/topology.png)

## Network Information

| Component | Configuration |
|---|---|
| Network | `192.168.1.0/24` |
| Default Gateway | `192.168.1.254` |
| DHCP Server | Router0 |
| DHCP Pool | LAB |
| Excluded Addresses | `192.168.1.1 - 192.168.1.10` |
| DHCP Snooping VLAN | VLAN 1 |
| Switches | Switch0, Switch1 |
| Clients | PC0, PC1, PC2 |

## 1. DHCP Server Configuration

Router0 acts as the DHCP server.

```cisco
ip dhcp excluded-address 192.168.1.1 192.168.1.10

ip dhcp pool LAB
 network 192.168.1.0 255.255.255.0
 default-router 192.168.1.254

interface GigabitEthernet0/0
 ip address 192.168.1.254 255.255.255.0
 no shutdown
```

## 2. DHCP Snooping Configuration

DHCP Snooping is enabled globally and on VLAN 1.

### Switch0

```cisco
ip dhcp snooping
ip dhcp snooping vlan 1
no ip dhcp snooping information option

interface FastEthernet0/2
 ip dhcp snooping trust
```

### Switch1

```cisco
ip dhcp snooping
ip dhcp snooping vlan 1
no ip dhcp snooping information option

interface FastEthernet0/4
 ip dhcp snooping trust
```

## 3. Key Concepts

| Feature | Description |
|---|---|
| DHCP Snooping | Protects against rogue DHCP servers. |
| Trusted Interface | Allows legitimate DHCP server messages. |
| Untrusted Interface | Blocks unauthorized DHCP server messages. |
| VLAN Configuration | Enables DHCP Snooping on specific VLANs. |
| Option 82 | DHCP Relay Agent Information option, disabled in this lab. |

**Important:** Interfaces are untrusted by default. Only interfaces leading toward the legitimate DHCP server should be configured as trusted.

## 4. Verification Commands

```cisco
show ip dhcp snooping
show ip dhcp snooping binding
show ip dhcp snooping statistics
show running-config
```

## 5. Expected Results

- DHCP Snooping is enabled on VLAN 1.
- Router0 provides IP addresses to the clients.
- Trusted interfaces allow legitimate DHCP server messages.
- Untrusted interfaces block rogue DHCP server responses.
- Clients receive their network configurations dynamically.

## What I Learned

- Understanding DHCP Snooping and its purpose.
- Configuring trusted and untrusted interfaces.
- Protecting Layer 2 networks against rogue DHCP servers.
- Understanding DHCP packet filtering.
- Verifying DHCP Snooping configurations.

---

**Lab Focus:** Network Security — DHCP Snooping

**Technology:** Cisco IOS / Packet Tracer