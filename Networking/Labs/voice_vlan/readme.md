# Voice VLAN Configuration — CCNA Lab

## Overview

This lab demonstrates how to configure **Voice VLANs and Data VLANs** on a Cisco network using a multilayer switch and a router.

The objective is to allow PCs and IP Phones to share the same physical switch port while keeping their traffic separated into different VLANs.

The lab also covers:
- Data VLAN and Voice VLAN configuration.
- VLAN trunking using IEEE 802.1Q.
- Router-on-a-Stick inter-VLAN routing.
- DHCP configuration for IP Phones.
- Basic Cisco IP Phone registration and extension assignment.

## Topology

![Voice VLAN Topology](images/topology.png)

## Network Addressing

| VLAN | Purpose | Network | Default Gateway |
|---|---|---|---|
| VLAN 10 | Data | 192.168.1.0/24 | 192.168.1.254 |
| VLAN 20 | Voice | 192.168.2.0/24 | 192.168.2.254 |

### Device Addressing

| Device | Interface / Type | IP Address |
|---|---|---|
| PC0 | FastEthernet0 | 192.168.1.1 |
| PC1 | FastEthernet0 | 192.168.1.2 |
| Router1 | G0/0.10 | 192.168.1.254 |
| Router1 | G0/0.20 | 192.168.2.254 |

IP Phones obtain their addresses dynamically through DHCP.

## Cabling

| Connection | Cable | Purpose |
|---|---|---|
| PC0 → IP Phone2 | Copper Straight-Through | Connect PC to phone |
| IP Phone2 → Multilayer Switch | Copper Straight-Through | Switch connectivity |
| PC1 → IP Phone3 | Copper Straight-Through | Connect PC to phone |
| IP Phone3 → Multilayer Switch | Copper Straight-Through | Switch connectivity |
| Multilayer Switch → Router1 | Copper Straight-Through | 802.1Q trunk |

## 1. VLAN and Switch Configuration

The switch ports connected to IP Phones are configured with a Data VLAN and a Voice VLAN.

### Access Ports

```cisco
interface FastEthernet0/1
 switchport access vlan 10
 switchport mode access
 switchport voice vlan 20

interface FastEthernet0/2
 switchport access vlan 10
 switchport mode access
 switchport voice vlan 20
```

- `switchport access vlan 10` assigns PC traffic to VLAN 10.
- `switchport voice vlan 20` assigns IP Phone voice traffic to VLAN 20.
- Both devices can use the same physical switch port while remaining logically separated.

### Trunk Configuration

```cisco
interface FastEthernet0/3
 switchport trunk encapsulation dot1q
 switchport mode trunk
 switchport trunk allowed vlan 10,20
```

The trunk carries both Data and Voice VLAN traffic between the switch and the router.

## 2. Router-on-a-Stick Configuration

The router uses subinterfaces to provide inter-VLAN routing.

### Data VLAN

```cisco
interface GigabitEthernet0/0.10
 encapsulation dot1Q 10
 ip address 192.168.1.254 255.255.255.0
```

### Voice VLAN

```cisco
interface GigabitEthernet0/0.20
 encapsulation dot1Q 20
 ip address 192.168.2.254 255.255.255.0
```

Each subinterface acts as the default gateway for its respective VLAN.

## 3. DHCP Configuration

A DHCP pool is configured for the Voice VLAN.

```cisco
ip dhcp excluded-address 192.168.2.250 192.168.2.254

ip dhcp pool IP_PHONES
 network 192.168.2.0 255.255.255.0
 default-router 192.168.2.254
```

The router dynamically assigns IP addresses to IP Phones.

**Additional configuration note:**

The original configuration also contains:

```cisco
option 150 ip 192.168.2.254
```

DHCP Option 150 provides IP Phones with the address of their TFTP server, which they can use to retrieve configuration files.

This option, along with the IP Telephony configuration below, was not part of my own CCNA configuration work. I went through it to understand how the phones operate, but Cisco IP Telephony provisioning is outside the CCNA topics covered by this lab.

## 4. Cisco IP Telephony Configuration

The router includes additional configuration for basic IP Phone registration and extension assignment.

```cisco
telephony-service
 max-ephones 5
 max-dn 5
 ip source-address 192.168.2.254 port 2000
 auto assign 1 to 5
```

### Extension Configuration

```cisco
ephone-dn 1
 number 1001

ephone-dn 2
 number 1002
```

### IP Phone Registration

```cisco
ephone 1
 device-security-mode none
 mac-address 00D0.FF22.925C
 type 7960
 button 1:1

ephone 2
 device-security-mode none
 mac-address 00D0.5814.B9B4
 type 7960
 button 1:2
```

These commands associate IP Phones with their MAC addresses and assign telephone extensions.

**Note:** The `telephony-service`, `ephone-dn`, and `ephone` configurations are included for documentation purposes. They are not the main learning objectives of this CCNA lab.

## 5. Verification

Useful commands for verifying the network configuration:

### Switch

```cisco
show vlan brief
show interfaces trunk
show interfaces FastEthernet0/1 switchport
show interfaces FastEthernet0/2 switchport
```

### Router

```cisco
show ip interface brief
show running-config
show ip dhcp binding
show ip dhcp pool
```

### Connectivity Tests

- Verify that PCs receive addresses from the Data VLAN.
- Verify that IP Phones receive addresses from the Voice VLAN.
- Verify that both VLANs use their correct default gateways.
- Test connectivity between devices in different VLANs.

## Key Takeaways

- A Voice VLAN separates voice traffic from regular data traffic.
- A single physical switch port can carry both PC and IP Phone traffic.
- `switchport access vlan` assigns the Data VLAN.
- `switchport voice vlan` assigns the Voice VLAN.
- 802.1Q trunking carries multiple VLANs between network devices.
- Router-on-a-Stick enables communication between VLANs.
- DHCP provides automatic IP addressing for IP Phones.
- DHCP Option 150 helps IP Phones locate their TFTP server.

---

**Topics practiced:** VLANs, Voice VLANs, Access Ports, 802.1Q Trunking, Router-on-a-Stick, Inter-VLAN Routing and DHCP.