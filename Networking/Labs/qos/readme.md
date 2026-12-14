# QoS Configuration — Traffic Classification & Marking

## Overview

This lab explores **Quality of Service (QoS)** configuration on Cisco routers to classify network traffic, prioritize important applications, allocate bandwidth, and mark packets using DSCP values.

The configuration uses Class Maps to identify different traffic types and a Policy Map to apply specific QoS actions.

> **Note:** This lab goes beyond the practical configuration requirements of the CCNA. Although understanding QoS concepts is relevant to networking, configuring Class Maps, Policy Maps, LLQ, bandwidth allocation, and DSCP marking in this level of detail is additional practice rather than a core CCNA configuration requirement.

## Network Topology

![QoS Lab Topology](images/topology.png)

## IP Addressing

| Device | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| PC0 | NIC | 192.168.1.1 | 255.255.255.0 |
| R1 | G0/0 | 192.168.1.254 | 255.255.255.0 |
| R1 | G0/1 | 203.0.113.1 | 255.255.255.252 |
| R2 | G0/0 | 203.0.113.2 | 255.255.255.252 |
| R2 | G0/1 | 10.10.15.254 | 255.255.255.0 |
| Server0 | NIC | 10.10.15.10 | 255.255.255.0 |

## Configuration

### 1. IP Addressing and Static Routing

Configured IP addresses on both routers and established connectivity between the two networks using static routes.

**R1:**
```cisco
interface GigabitEthernet0/0
 ip address 192.168.1.254 255.255.255.0

interface GigabitEthernet0/1
 ip address 203.0.113.1 255.255.255.252

ip route 10.10.15.0 255.255.255.0 203.0.113.2
```

**R2:**
```cisco
interface GigabitEthernet0/0
 ip address 203.0.113.2 255.255.255.252

interface GigabitEthernet0/1
 ip address 10.10.15.254 255.255.255.0

ip route 192.168.1.0 255.255.255.0 203.0.113.1
```

### 2. Traffic Classification — Class Maps

Created three Class Maps to identify different types of network traffic based on their protocols.

```cisco
class-map match-all HTTPS_MAP
 match protocol https

class-map match-all HTTP_MAP
 match protocol http

class-map match-all ICMP_MAP
 match protocol icmp
```

| Class Map | Matched Traffic |
|---|---|
| HTTPS_MAP | HTTPS traffic |
| HTTP_MAP | HTTP traffic |
| ICMP_MAP | ICMP traffic |

### 3. QoS Policy — Policy Map

Created a Policy Map named `G0/1_OUT` to define how each traffic class should be handled.

```cisco
policy-map G0/1_OUT

 class HTTPS_MAP
  priority percent 10
  set ip dscp af31

 class HTTP_MAP
  bandwidth percent 10
  set ip dscp af32

 class ICMP_MAP
  bandwidth percent 5
  set ip dscp cs2
```

### 4. Applying the QoS Policy

Applied the policy outbound on R1's GigabitEthernet0/1 interface, which connects R1 to R2.

```cisco
interface GigabitEthernet0/1
 service-policy output G0/1_OUT
```

## QoS Configuration Summary

| Traffic | QoS Treatment | DSCP Marking |
|---|---|---|
| HTTPS | Priority Queue — 10% | AF31 |
| HTTP | Bandwidth Guarantee — 10% | AF32 |
| ICMP | Bandwidth Guarantee — 5% | CS2 |

## Understanding the Commands

| Command | Purpose |
|---|---|
| `class-map` | Creates a traffic classification group. |
| `match protocol` | Identifies traffic based on its application protocol. |
| `policy-map` | Defines QoS actions for classified traffic. |
| `priority percent` | Assigns priority bandwidth to a traffic class using LLQ. |
| `bandwidth percent` | Guarantees a minimum bandwidth share during congestion. |
| `set ip dscp` | Marks packets with a specific DSCP value. |
| `service-policy output` | Applies the QoS policy to outgoing interface traffic. |

## Verification Commands

```cisco
show class-map
show policy-map
show policy-map interface g0/1
show ip interface brief
show ip route
```

The `show policy-map interface g0/1` command is particularly useful for inspecting the applied policy and monitoring traffic statistics for each class.

## Key Takeaways

- Understood the purpose of QoS in managing network traffic.
- Learned how to classify traffic using Class Maps.
- Configured Policy Maps to apply different QoS treatments.
- Used Low Latency Queuing (LLQ) to prioritize HTTPS traffic.
- Configured bandwidth guarantees for HTTP and ICMP.
- Applied DSCP markings to identify different traffic classes.
- Learned how to apply an outbound service policy to a router interface.
- Practiced additional Cisco QoS configuration beyond the CCNA practical requirements.

---

**Lab Environment:** Cisco Packet Tracer

**Topics:** Quality of Service (QoS), Traffic Classification, Class Maps, Policy Maps, LLQ, Bandwidth Allocation, DSCP Marking, Static Routing.