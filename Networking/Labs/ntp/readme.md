# NTP Authentication & Time Synchronization

## Overview

In this lab, I configured Network Time Protocol (NTP) with authentication between four Cisco routers.

The objective was to synchronize the routers' clocks using a hierarchical NTP configuration and secure time synchronization with MD5 authentication.

- R1 acts as the NTP Master.
- R2 synchronizes with R1 and distributes time to R3 and R4.
- R3 and R4 act as NTP clients.
- NTP authentication is configured using a shared key.

## Topology

![NTP Authentication Topology](images/topology.png)

## IP Addressing

| Router | Interface | IP Address | Connected To |
|---|---|---|---|
| R1 | G0/1 | 203.0.113.1/30 | R2 |
| R1 | Loopback0 | 1.1.1.1/32 | - |
| R2 | G0/0 | 203.0.113.2/30 | R1 |
| R2 | G0/1 | 192.168.13.1/30 | R3 |
| R2 | G0/2 | 192.168.12.2/30 | R4 |
| R3 | G0/0 | 192.168.13.2/30 | R2 |
| R3 | G0/1 | 192.168.23.1/30 | R4 |
| R4 | G0/0 | 192.168.12.1/30 | R2 |
| R4 | G0/1 | 192.168.23.2/30 | R3 |

## Network Subnets

| Network | Subnet Mask |
|---|---|
| R1 – R2 | 203.0.113.0/30 |
| R2 – R3 | 192.168.13.0/30 |
| R2 – R4 | 192.168.12.0/30 |
| R3 – R4 | 192.168.23.0/30 |

## Cable Connections

| Connection | Cable Type | Reason |
|---|---|---|
| R1 – R2 | Copper Cross-Over | Direct Ethernet connection between routers |
| R2 – R3 | Copper Cross-Over | Direct Ethernet connection between routers |
| R2 – R4 | Copper Cross-Over | Direct Ethernet connection between routers |
| R3 – R4 | Copper Cross-Over | Direct Ethernet connection between routers |

*Note: Copper Cross-Over is the traditional choice for directly connecting similar Ethernet devices.*

## NTP Hierarchy

```text
              R1
          NTP MASTER
               |
               |
              R2
       NTP CLIENT / SERVER
           /       \
          /         \
         R3         R4
      NTP CLIENT  NTP CLIENT
```

## NTP Configuration

### Router 1 – NTP Master

```cisco
ntp authentication-key 1 md5 08224F4008 7
ntp authenticate
ntp trusted-key 1
ntp master 1
```

### Router 2 – NTP Client and Server

```cisco
ntp authentication-key 1 md5 08224F4008 7
ntp authenticate
ntp trusted-key 1
ntp server 203.0.113.1 key 1
```

### Router 3 – NTP Client

```cisco
ntp authentication-key 1 md5 08224F4008 7
ntp authenticate
ntp trusted-key 1
ntp server 192.168.13.1 key 1
```

### Router 4 – NTP Client

```cisco
ntp authentication-key 1 md5 08224F4008 7
ntp authenticate
ntp trusted-key 1
ntp server 192.168.12.2 key 1
```

## Important Commands

| Command | Description |
|---|---|
| `ntp master 1` | Configures the router as an NTP master |
| `ntp server IP key 1` | Configures an NTP server |
| `ntp authentication-key 1 md5 KEY 7` | Defines an MD5 authentication key |
| `ntp authenticate` | Enables NTP authentication |
| `ntp trusted-key 1` | Marks key 1 as trusted |
| `clock timezone GMT 0` | Configures the timezone |
| `show ntp status` | Displays NTP synchronization status |
| `show ntp associations` | Displays NTP associations |
| `show ntp associations detail` | Displays detailed association information |
| `show clock` | Displays the current router clock |

## Verification

The following tests were performed:

- Successfully pinged directly connected routers.
- Verified NTP associations on all routers.
- Checked NTP synchronization status.
- Verified that the clocks were synchronized correctly.

## Key Concepts Learned

- NTP uses UDP port 123.
- NTP provides time synchronization across network devices.
- NTP authentication uses a shared key to authenticate time sources.
- Trusted keys determine which authentication keys are accepted.
- NTP can be distributed hierarchically through multiple routers.
- A router can act as an NTP client while also serving time to other clients.

## Lab Status

**Completed Successfully**