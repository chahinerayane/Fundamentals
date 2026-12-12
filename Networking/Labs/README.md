# Networking Fundamentals — CCNA Labs

This directory contains single-topic hands-on labs covering core CCNA networking concepts, switching, routing, network services, and basic device security.

> Looking for multi-device topologies and network attack/defense simulations?  
> **COMING SOON ⌛**

---

## 1. Addressing & Physical Foundations

| Topic | Folder | Description |
|---|---|---|
| Cabling & Physical Layer | [cables/](./cables/) | Straight-through, crossover, rollover cables, and interface fundamentals |
| IPv4 Addressing | [ipv4/](./ipv4/) | IPv4 classes, subnet masks, and basic host connectivity |
| VLSM | [vlsm/](./vlsm/) | Variable Length Subnet Masking and efficient IP allocation |
| IPv6 Addressing | [ipv6/](./ipv6/) | Global Unicast, Link-Local, EUI-64, and SLAAC configuration |

## 2. Layer 2 Switching & Redundancy

| Topic | Folder | Description |
|---|---|---|
| Ethernet LAN Switching | [ethernet_lan_switching/](./ethernet_lan_switching/) | MAC address tables, frame forwarding, and switch basics |
| VLANs | [vlan/](./vlan/) | Access ports, VLAN segmentation, and management VLANs |
| Trunking | [trunk/](./trunk/) | 802.1Q encapsulation, native VLANs, and allowed VLAN lists |
| DTP & VTP | [dtp_vtp/](./dtp_vtp/) | Dynamic Trunking Protocol and VLAN Trunking Protocol |
| Spanning Tree Protocol | [stp/](./stp/) | Classic 802.1D STP, port states, and Root Bridge election |
| PVST+ | [pvst+/](./pvst+/) | Per-VLAN Spanning Tree Plus and per-VLAN root tuning |
| Rapid STP | [rstp/](./rstp/) | 802.1w RSTP, PortFast, and BPDU Guard |
| EtherChannel | [ethernet_channel/](./ethernet_channel/) | Link aggregation using LACP and PAgP |
| VLAN Capstone | [MegaLab-VLAN/](./MegaLab-VLAN/) | Combined switching lab integrating VLANs, trunks, STP, and EtherChannel |

## 3. Layer 3 Routing & First-Hop Redundancy

| Topic | Folder | Description |
|---|---|---|
| Layer 3 Switching | [l3_switching/](./l3_switching/) | Inter-VLAN routing using SVIs and routed switch ports |
| Static Routing | [static_route/](./static_route/) | Next-hop, exit-interface, default, and floating static routes |
| OSPF | [ospf/](./ospf/) | Single-area OSPFv2, neighbor adjacencies, and DR/BDR election |
| EIGRP | [eigrp/](./eigrp/) | EIGRP metric calculation, Feasible Successors, and DUAL |
| HSRP | [hsrp/](./hsrp/) | Hot Standby Router Protocol for default gateway redundancy |

## 4. Network Services & Management

| Topic | Folder | Description |
|---|---|---|
| DHCP | [dhcp/](./dhcp/) | Router DHCP pools, excluded addresses, and `ip helper-address` |
| DNS | [dns/](./dns/) | Hostname resolution and DNS server configuration |
| NTP | [ntp/](./ntp/) | Network Time Protocol synchronization across network devices |
| SNMP | [snmp/](./snmp/) | Simple Network Management Protocol monitoring and traps |
| Syslog | [syslog/](./syslog/) | Centralized logging and severity levels |

## 5. Access Control & Device Security

| Topic | Folder | Description |
|---|---|---|
| Standard ACLs | [standard_acl/](./standard_acl/) | Source-based traffic filtering and VTY line restrictions |
| Extended ACLs | [extended_acl/](./extended_acl/) | Protocol, port, source, and destination traffic filtering |
| Basic Device Security | [basic_device_security/](./basic_device_security/) | Console/VTY passwords, banners, and port security |
| SSH Remote Management | [ssh/](./ssh/) | Secure remote switch management using SSHv2, local authentication, and standard ACLs |

## 6. Network Address Translation (NAT)

| Topic | Folder | Description |
|---|---|---|
| Static NAT | [static_nat/](./static_nat/) | One-to-one private-to-public IPv4 address translation |
| NAT Overload (PAT) | [nat_overload/](./nat_overload/) | Port Address Translation using a NAT pool and an outside interface address |

---

**More labs coming soon!**