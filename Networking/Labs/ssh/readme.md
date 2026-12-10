# SSH Remote Management – Cisco Packet Tracer

## Overview

This lab focuses on configuring **Secure Shell (SSH)** for secure remote management of a Cisco switch.

The objective is to:
- Enable SSH version 2 on SW2.
- Configure local authentication using a username and password.
- Restrict remote access using a standard ACL.
- Allow SSH connections only from the authorized PC (PC0).
- Configure routing between two different networks to ensure connectivity.

## Network Topology

![SSH Remote Management Topology](images/topology.png)

## IP Addressing Table

| Device | Interface | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|---|
| PC0 | FastEthernet0 | 192.168.1.1 | 255.255.255.0 | 192.168.1.254 |
| R0 | G0/0 | 10.0.0.1 | 255.255.255.252 | - |
| R0 | G0/1 | 192.168.1.254 | 255.255.255.0 | - |
| R1 | G0/0 | 192.168.2.254 | 255.255.255.0 | - |
| R1 | G0/1 | 10.0.0.2 | 255.255.255.252 | - |
| SW2 | VLAN 1 | 192.168.2.253 | 255.255.255.0 | 192.168.2.254 |

## Cable Connections

| Connection | Cable Type | Reason |
|---|---|---|
| PC0 – Switch0 | Copper Straight-Through | PC to switch |
| Switch0 – R0 | Copper Straight-Through | Switch to router |
| R0 – R1 | Copper Cross-Over | Router to router |
| R1 – SW2 | Copper Straight-Through | Router to switch |
| SW2 – Laptop0 | Copper Straight-Through | Laptop to switch |

## Configuration

### 1. Router Configuration

Both routers are configured with their respective LAN and transit interfaces.

**R0:**
```cisco
interface g0/0
 ip address 10.0.0.1 255.255.255.252
 no shutdown

interface g0/1
 ip address 192.168.1.254 255.255.255.0
 no shutdown

ip route 0.0.0.0 0.0.0.0 10.0.0.2
```

**R1:**
```cisco
interface g0/0
 ip address 192.168.2.254 255.255.255.0
 no shutdown

interface g0/1
 ip address 10.0.0.2 255.255.255.252
 no shutdown

ip route 0.0.0.0 0.0.0.0 10.0.0.1
```

### 2. Enable SSH on SW2

Configure the hostname, domain name, local user account, and SSH version.

```cisco
hostname SW2
ip domain-name myoffice.ma

username item privilege 1 secret <password>

ip ssh version 2
```

Generate the RSA keys required for SSH:

```cisco
crypto key generate rsa
```

Choose an appropriate modulus when prompted.

### 3. Configure Access Control List

Create a standard ACL that permits only PC0 to access the switch remotely.

```cisco
access-list 1 permit host 192.168.1.1
```

### 4. Configure VTY Lines

Apply local authentication, restrict incoming connections using ACL 1, and allow SSH only.

```cisco
line vty 0 4
 access-class 1 in
 exec-timeout 5 15
 login local
 transport input ssh

line vty 5 15
 access-class 1 in
 exec-timeout 5 15
 login local
 transport input ssh
```

### 5. Configure the Switch Management Interface

Assign an IP address to VLAN 1 and configure its default gateway.

```cisco
interface vlan 1
 ip address 192.168.2.253 255.255.255.0
 no shutdown

ip default-gateway 192.168.2.254
```

## Verification Commands

**Check SSH configuration:**
```cisco
show ip ssh
show running-config
```

**Check ACL configuration:**
```cisco
show access-lists
```

**Check IP connectivity:**
```cisco
ping 192.168.2.253
ping 10.0.0.2
```

**Connect to SW2 from PC0:**

```bash
ssh -l item 192.168.2.253
```

Enter the configured local user password when prompted.

## Key Concepts Learned

- SSH provides encrypted remote access, unlike Telnet.
- SSH version 2 offers improved security.
- RSA keys are required to establish SSH connections.
- Local authentication uses usernames and passwords configured on the device.
- Standard ACLs filter traffic based on source IP addresses.
- `access-class` applies an ACL to incoming VTY connections.
- `transport input ssh` prevents Telnet access.
- A switch management SVI allows remote management through an IP address.
- `ip default-gateway` allows a Layer 2 switch to communicate with devices outside its local subnet.

## Conclusion

This lab demonstrates how to secure remote switch management using SSH and standard ACLs.

Only PC0 (192.168.1.1) is authorized to establish an SSH connection to SW2, while other source addresses are denied by the implicit deny rule of the ACL.

The lab combines SSH configuration, local authentication, access control, and static routing in a small network environment.