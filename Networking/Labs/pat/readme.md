# NAT Overload (PAT) Lab: Pool-Based and Interface-Based

## Overview

This lab configures **dynamic NAT with overload (PAT)** on two edge routers, each using a different method:

| Router | Site | Method |
|--------|------|--------|
| **R1** | IT (192.168.1.0/24) | PAT using a **NAT pool** (`IT_POOL`) |
| **Router4** | HR (192.168.2.0/24) | PAT using the **outside interface IP** |

Both LANs reach a simulated Internet server (`8.8.8.8`) through **R2**, which acts as the ISP router. Private addresses are never forwarded into the "Internet" side. They are translated at the edge first.

## Learning Objectives

- Understand why private IPv4 addresses (RFC 1918) need NAT to reach the Internet
- Understand the difference between static NAT, dynamic NAT, and PAT (overload)
- Configure PAT with a pool and with an interface
- Identify inside local / inside global addresses
- Verify translations using Packet Tracer simulation mode and `show ip nat` commands

## Topology

![Topology](images/topology.png)

```
 IT  192.168.1.0/24                                           HR  192.168.2.0/24
 PC0 .1  PC1 .2  PC2 .3                                       PC7 .1  PC8 .2  PC9 .3
     \    |    /                                                  \    |    /
      Switch0                                                      Switch4
         |                                                            |
        .254                                                         .254
        [R1]  Gi0/1 .1 ---- 203.0.113.0/30 ---- .2 [R2] .2 ---- 203.0.114.0/30 ---- .1 Gi0/1 [Router4]
                                                    |Gi0/1 .7
                                                 Switch3
                                                    |
                                                 8.8.8.8 (Server)
```

## Addressing Table

| Device | Interface | IP Address | Subnet Mask | NAT Role |
|--------|-----------|------------|-------------|----------|
| R1 | Gi0/0 | 192.168.1.254 | 255.255.255.0 | inside |
| R1 | Gi0/1 | 203.0.113.1 | 255.255.255.252 | outside |
| R2 | Gi0/0 | 203.0.113.2 | 255.255.255.252 | n/a |
| R2 | Gi0/1 | 8.8.8.7 | 255.0.0.0 | n/a |
| R2 | Gi0/2 | 203.0.114.2 | 255.255.255.252 | n/a |
| Router4 | Gi0/0 | 192.168.2.254 | 255.255.255.0 | inside |
| Router4 | Gi0/1 | 203.0.114.1 | 255.255.255.252 | outside |
| Server | NIC | 8.8.8.8 | 255.0.0.0 | n/a |

**Hosts**

| Network | Hosts | Gateway |
|---------|-------|---------|
| IT, 192.168.1.0/24 | PC0 `.1`, PC1 `.2`, PC2 `.3` | 192.168.1.254 |
| HR, 192.168.2.0/24 | PC7 `.1`, PC8 `.2`, PC9 `.3` | 192.168.2.254 |

**NAT pool on R1:** `IT_POOL` = `100.0.0.1` to `100.0.0.3` (netmask `255.255.255.0`)

## NAT Terminology

| Term | Meaning in this lab |
|------|---------------------|
| Inside local | Private host address, e.g. `192.168.1.1` |
| Inside global | Public address after translation, e.g. `100.0.0.1` (R1) or `203.0.114.1` (Router4) |
| Outside local / global | `8.8.8.8` (the same on both sides, since no outside translation is done) |

## Configuration

### R1: PAT with a pool

```
hostname R1
!
interface GigabitEthernet0/0
 ip address 192.168.1.254 255.255.255.0
 ip nat inside
 no shutdown
!
interface GigabitEthernet0/1
 ip address 203.0.113.1 255.255.255.252
 ip nat outside
 no shutdown
!
! Which inside hosts are allowed to be translated
access-list 1 permit 192.168.1.0 0.0.0.255
!
! Pool of public addresses
ip nat pool IT_POOL 100.0.0.1 100.0.0.3 netmask 255.255.255.0
!
! Translate the ACL-matched traffic using the pool, with overload (PAT)
ip nat inside source list 1 pool IT_POOL overload
!
ip route 0.0.0.0 0.0.0.0 203.0.113.2
```

### Router4: PAT with the outside interface

```
hostname Router4
!
interface GigabitEthernet0/0
 ip address 192.168.2.254 255.255.255.0
 ip nat inside
 no shutdown
!
interface GigabitEthernet0/1
 ip address 203.0.114.1 255.255.255.252
 ip nat outside
 no shutdown
!
access-list 1 permit 192.168.2.0 0.0.0.255
!
! Translate to the IP address of Gi0/1, with overload (PAT)
ip nat inside source list 1 interface GigabitEthernet0/1 overload
!
ip route 0.0.0.0 0.0.0.0 203.0.114.2
```

### R2: ISP / Internet router (no NAT)

```
hostname R2
!
interface GigabitEthernet0/0
 ip address 203.0.113.2 255.255.255.252
 no shutdown
!
interface GigabitEthernet0/1
 ip address 8.8.8.7 255.0.0.0
 no shutdown
!
interface GigabitEthernet0/2
 ip address 203.0.114.2 255.255.255.252
 no shutdown
!
! Return route to R1's NAT pool (the IT public addresses)
ip route 100.0.0.0 255.255.255.0 203.0.113.1
```

R2 has no default routes. It only needs the pool route above, plus its directly connected networks: both `/30` links (including `203.0.114.0/30`, where Router4's public address `203.0.114.1` lives) and `8.8.8.0/8`. Using a specific route for the pool avoids replies being load-shared toward Router4 by two equal-cost defaults.

## Verification

### 1. Ping the server from an inside PC

From any PC in IT or HR:

```
ping 8.8.8.8
```

### 2. Packet Tracer simulation mode: before and after NAT

Sending an ICMP echo request (type 8) from each IT host to `8.8.8.8` and inspecting the PDU at R1:

| Source host | IN layers (Gi0/0), inside local | OUT layers (Gi0/1), inside global | Destination |
|-------------|---------------------------------|-----------------------------------|-------------|
| PC0 (192.168.1.1) | `192.168.1.1` | `100.0.0.1` | `8.8.8.8` |
| PC1 (192.168.1.2) | `192.168.1.2` | `100.0.0.1` | `8.8.8.8` |
| PC2 (192.168.1.3) | `192.168.1.3` | `100.0.0.1` | `8.8.8.8` |

![PC0 PDU at R1](images/pdu_pc0.png)
![PC1 PDU at R1](images/pdu_pc1.png)
![PC2 PDU at R1](images/pdu_pc2.png)

**What to observe**

- **Layer 3:** the source IP changes from private (`192.168.1.x`) to public (`100.0.0.1`). The destination `8.8.8.8` is unchanged.
- **Layer 2:** the Ethernet header is rebuilt at every hop. The inbound frame has the PC's MAC as source and R1 Gi0/0 as destination. The outbound frame has R1 Gi0/1 (`000B.BE8D.7502`) as source and R2 (`0001.C904.A801`) as destination.
- **All three PCs share the same inside global address (`100.0.0.1`).** This is overload (PAT): the router tells the flows apart using **different source port numbers** (or ICMP identifiers), so a single public IP can serve many hosts.

### 3. Router commands

On **R1** and **Router4**:

```
show ip nat translations
show ip nat statistics
```

Expected output on R1 (example format; ports and IDs will vary):

```
Pro  Inside global       Inside local        Outside local      Outside global
icmp 100.0.0.1:1         192.168.1.1:1       8.8.8.8:1          8.8.8.8:1
icmp 100.0.0.1:2         192.168.1.2:2       8.8.8.8:2          8.8.8.8:2
```

Expected on Router4: inside global is `203.0.114.1:<port>` for all HR hosts.

To reset and re-test:

```
clear ip nat translation *
```

## Static NAT vs Dynamic NAT vs PAT

| Type | Mapping | Public IPs needed | Command |
|------|---------|-------------------|---------|
| Static NAT | 1 private to 1 public, permanent | 1 per host | `ip nat inside source static <local> <global>` |
| Dynamic NAT | 1 private to 1 public from a pool, on demand | 1 per active host | `ip nat inside source list <acl> pool <name>` |
| **PAT (overload)** | Many private to 1 (or few) public, by port | 1 or a few | `... overload` |

This lab uses **PAT in both forms**: pool + `overload` on R1, and `interface` + `overload` on Router4.

## Files

```
.
├── README.md
├── images/
│   ├── topology.png
│   ├── pdu_pc0.png
│   ├── pdu_pc1.png
│   └── pdu_pc2.png
└── nat_overload.pkt
```

## Conclusion

Both edge routers hide their private LANs behind public addresses using PAT. R1 uses a pool (`100.0.0.1 to 100.0.0.3`) and Router4 uses the address of its outside interface (`203.0.114.1`). Packet Tracer's PDU inspection confirms the source IP is rewritten at the NAT boundary while Layer 2 headers are rebuilt at each hop.
