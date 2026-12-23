# HSRP & STP Load Balancing

## Overview

This lab demonstrates network redundancy and load balancing using **HSRP (Hot Standby Router Protocol)** and **Rapid-PVST+**.

Two distribution switches provide redundant default gateways for two VLANs. HSRP and STP priorities are configured to distribute traffic across both distribution switches while maintaining redundancy.

## Topology

![HSRP and STP Load Balancing Topology](images/topology.png)

## Network Design

| VLAN | Network | Virtual Gateway | Active HSRP Switch | STP Root |
|---|---|---|---|---|
| VLAN 10 | 192.168.1.0/24 | 192.168.1.254 | DWS1 | DWS1 |
| VLAN 20 | 192.168.2.0/24 | 192.168.2.254 | DWS2 | DWS2 |

## Devices

| Device | Role |
|---|---|
| DWS1 | Distribution Switch 1 |
| DWS2 | Distribution Switch 2 |
| ASW1 | Access Switch for VLAN 10 |
| ASW2 | Access Switch for VLAN 20 |
| PC0 | VLAN 10 Host |
| PC1 | VLAN 20 Host |

## Configuration

### 1. Access Switches

- ASW1 connects PC0 to VLAN 10.
- ASW2 connects PC1 to VLAN 20.
- Trunk links carry VLANs 10 and 20.
- Rapid-PVST+ is enabled on both switches.

### 2. Rapid-PVST+ Configuration

DWS1 is configured as the root bridge for VLAN 10 and DWS2 for VLAN 20.

**DWS1:**
```cisco
spanning-tree mode rapid-pvst

spanning-tree vlan 10 priority 24576
spanning-tree vlan 20 priority 28672
```

**DWS2:**
```cisco
spanning-tree mode rapid-pvst

spanning-tree vlan 20 priority 24576
spanning-tree vlan 10 priority 28672
```

### 3. HSRP Configuration

HSRP provides redundant default gateways using virtual IP addresses.

**DWS1:**
```cisco
interface vlan 10
 ip address 192.168.1.3 255.255.255.0
 standby version 2
 standby 10 ip 192.168.1.254
 standby 10 priority 105
 standby 10 preempt

interface vlan 20
 ip address 192.168.2.3 255.255.255.0
 standby version 2
 standby 20 ip 192.168.2.254
 standby 20 priority 95
 standby 20 preempt
```

**DWS2:**
```cisco
interface vlan 10
 ip address 192.168.1.2 255.255.255.0
 standby version 2
 standby 10 ip 192.168.1.254
 standby 10 priority 95
 standby 10 preempt

interface vlan 20
 ip address 192.168.2.2 255.255.255.0
 standby version 2
 standby 20 ip 192.168.2.254
 standby 20 priority 105
 standby 20 preempt
```

## Load Balancing

Traffic is distributed between the two distribution switches:

- **VLAN 10:** DWS1 is the active HSRP router and STP root bridge.
- **VLAN 20:** DWS2 is the active HSRP router and STP root bridge.

This alignment helps avoid unnecessary traffic forwarding through the non-root distribution switch.

If one distribution switch fails, the other can take over gateway responsibilities through HSRP.

## Verification Commands

```cisco
show spanning-tree
show spanning-tree vlan 10
show spanning-tree vlan 20

show standby brief
show standby

show interfaces trunk
show vlan brief
```

## Key Concepts Learned

- HSRP Version 2
- HSRP Priority and Preemption
- Virtual IP Addresses
- First Hop Redundancy Protocols (FHRP)
- Rapid-PVST+
- STP Root Bridge Election
- VLAN-Based Load Balancing
- Network Redundancy and Failover
