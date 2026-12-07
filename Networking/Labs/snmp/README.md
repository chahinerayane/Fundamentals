# SNMP Configuration and Monitoring

## Overview

In this lab, I configured **SNMP (Simple Network Management Protocol)** on a Cisco router and used the PC's MIB Browser to retrieve information from the router.

The objective was to understand SNMP community strings, MIBs, OIDs, and basic network monitoring.

## Topology

![SNMP topology](images/topology.png)

| Device | Interface | IP Address |
|---|---|---|
| Router0 (R1) | G0/0 | 192.168.1.254/24 |
| PC0 | FastEthernet0 | 192.168.1.1/24 |
| Switch0 | Layer 2 | — |

**Network:** `192.168.1.0/24`

## Cabling

| Connection | Cable | Purpose |
|---|---|---|
| Router0 – Switch0 | Copper Straight-Through | Connects the router to the LAN |
| Switch0 – PC0 | Copper Straight-Through | Connects the PC to the LAN |

## SNMP Configuration

Configured two SNMP community strings on the router:

```cisco
snmp-server community user1 RO
snmp-server community user2 RW
```

| Community | Permission | Description |
|---|---|---|
| user1 | RO | Read-only access |
| user2 | RW | Read-write access |

## MIB Browser

The MIB Browser provides access to MIB objects used to monitor and retrieve information from network devices.

### System MIB

Located under `iso.org.dod.internet.mgmt.mib-2.system`.

| Object | Description |
|---|---|
| sysDescr | System and IOS description |
| sysObjectID | Identifies the device's object identifier |
| sysUpTime | Time since the network management portion was initialized |
| sysContact | Contact information |
| sysName | Device hostname |
| sysLocation | Device location |

### Interfaces MIB

Located under `iso.org.dod.internet.mgmt.mib-2.interfaces`.

| Object | Description |
|---|---|
| ifNumber | Number of network interfaces |
| ifTable | Interface table |
| ifEntry | Individual interface entry |
| ifIndex | Interface index |
| ifDescr | Interface description |
| ifType | Interface type |
| ifMtu | Maximum Transmission Unit |
| ifSpeed | Interface speed |
| ifPhysAddress | Physical address |
| ifAdminStatus | Administrative interface status |
| ifOperStatus | Operational interface status |

### Other MIB Categories Visible in the Browser

- IP
- OSPF
- RIP2
- Private
- router_advip MIBs
- switch_L2 MIBs
- switch_multiLayer MIBs

## SNMP Testing

From PC0, I connected to the router using the MIB Browser.

**Target address:** `192.168.1.254`  
**Operation:** `Get`

### 1. sysUpTime

**OID:** `1.3.6.1.2.1.1.3.0`

The query returned the router uptime.

![sysUpTime query result](images/sysUpTime.png)

### 2. sysName

**OID:** `1.3.6.1.2.1.1.5.0`

The query returned the router hostname: `R1`.

![sysName query result](images/sysName.png)

### 3. sysDescr

**OID:** `1.3.6.1.2.1.1.1.0`

The query returned the Cisco IOS software description.

![sysDescr query result](images/sysDescr.png)

### 4. ifDescr

**OID:** `1.3.6.1.2.1.2.2.1.2`

The query returned the interface descriptions:

| Interface Index | Description |
|---|---|
| 1 | Vlan1 |
| 2 | GigabitEthernet0/0 |
| 3 | GigabitEthernet0/1 |
| 4 | GigabitEthernet0/2 |

![ifDescr query result](images/ifDescr.png)

## Key Commands

```cisco
! Configure Read-Only community
snmp-server community user1 RO

! Configure Read-Write community
snmp-server community user2 RW

! Verify the configuration
show running-config
```

## What I Learned

- Configuring SNMP community strings with RO and RW permissions.
- Understanding the structure of MIBs and OIDs.
- Navigating system and interface MIB objects.
- Using a MIB Browser to retrieve router information remotely.
- Reading system details and interface descriptions through SNMP.

## Conclusion

Successfully configured SNMP on a Cisco router and used PC0 as an SNMP manager to retrieve system and interface information through the MIB Browser.

**Security note:** SNMPv1/v2c community strings are not encrypted. For production networks, SNMPv3 is preferred because it supports authentication and encryption.
