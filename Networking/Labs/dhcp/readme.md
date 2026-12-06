# Interdepartmental Network Connectivity – Packet Tracer

## Overview

This lab focuses on connecting two different departments (IT and HR) through two routers.

The objective is to establish communication between both LANs, configure DHCP for automatic IP assignment, and provide DNS services through a separate network.

The lab also demonstrates static routing, default routing, and end-to-end connectivity.

## Topology

![Network Topology](images/topology.png)

### Network Architecture

- **R1:** IT Department router.
- **R2:** HR Department router.
- **DNS Server:** Connected to R2 through a separate network.
- **IT LAN:** `192.168.1.0/24`
- **HR LAN:** `192.168.2.0/24`
- **DNS Network:** `10.10.10.0/24`
- **WAN Link:** `203.0.113.0/30`

## IP Addressing

### Router Interfaces

| Device | Interface | IP Address | Network |
|---|---|---|---|
| R1 | G0/0 | 203.0.113.1/30 | WAN |
| R1 | G0/1 | 192.168.1.1/24 | IT |
| R2 | G0/0 | 203.0.113.2/30 | WAN |
| R2 | G0/1 | 192.168.2.1/24 | HR |
| R2 | G0/2 | 10.10.10.2/24 | DNS |

### Servers

| Device | IP Address | Default Gateway |
|---|---|---|
| DNS Server | 10.10.10.1/24 | 10.10.10.2 |

### DHCP Configuration

Both routers provide DHCP services for their respective departments.

| Department | Network | Default Gateway | DNS Server |
|---|---|---|---|
| IT | 192.168.1.0/24 | 192.168.1.1 | 10.10.10.1 |
| HR | 192.168.2.0/24 | 192.168.2.1 | 10.10.10.1 |

The first ten addresses in each LAN are excluded from DHCP allocation.

## Cabling

| Connection | Cable | Purpose |
|---|---|---|
| PC – Switch | Copper Straight-Through | Connects end devices to the LAN |
| Switch – Router | Copper Straight-Through | Connects each LAN to its gateway |
| R1 – R2 | Copper Crossover | Direct Ethernet connection between routers |
| R2 – DNS Network | Copper Straight-Through | Connects the router to the DNS network |

*Cable types should match the actual Packet Tracer connections.*

## Routing Configuration

### R1 – Default Route

R1 forwards traffic destined for remote networks to R2.

```cisco
ip route 0.0.0.0 0.0.0.0 203.0.113.2
```

### R2 – Static Route

R2 uses a static route to reach the IT network.

```cisco
ip route 192.168.1.0 255.255.255.0 203.0.113.1
```

## DHCP Configuration

### R1 – IT Department

```cisco
ip dhcp excluded-address 192.168.1.1 192.168.1.10

ip dhcp pool IT
 network 192.168.1.0 255.255.255.0
 default-router 192.168.1.1
 dns-server 10.10.10.1
```

### R2 – HR Department

```cisco
ip dhcp excluded-address 192.168.2.1 192.168.2.10

ip dhcp pool HR
 network 192.168.2.0 255.255.255.0
 default-router 192.168.2.1
 dns-server 10.10.10.1
```

## DNS Configuration

The DNS server uses the static address `10.10.10.1`.

Both routers are configured with the DNS server address:

```cisco
ip name-server 10.10.10.1
```

The DHCP pools also distribute this DNS address to clients automatically.

DNS records are configured on the DNS server to resolve domain names to their corresponding IP addresses.

## Verification Commands

### DHCP

```cisco
show ip dhcp binding
show ip dhcp pool
```

### Routing

```cisco
show ip route
show ip interface brief
```

### Connectivity

From the PCs:

```bash
ipconfig
ping 192.168.1.1
ping 192.168.2.1
ping 10.10.10.1
```

Test DNS resolution:

```bash
nslookup <domain-name>
ping <domain-name>
```

## Results

- DHCP successfully assigns IP addresses to IT and HR clients.
- Both routers have the required routing entries.
- The two departmental networks can communicate.
- The DNS server is reachable through the HR router.
- End-to-end ping connectivity was successfully tested.

## Key Concepts Practiced

- DHCP configuration and address allocation.
- Static routing and default routes.
- Interdepartmental network communication.
- DNS configuration and name resolution.
- Router interface configuration.
- Network troubleshooting and connectivity testing.

---

**Conclusion**

This lab demonstrates how two separate departmental networks can communicate through routers while sharing centralized DNS services. It combines basic routing, DHCP, and DNS into one practical Packet Tracer topology.