# Switch Port Security — CCNA Lab

## 1. Overview

This lab focuses on configuring and testing **Switch Port Security** in Cisco Packet Tracer.

The objective is to control which devices are allowed to connect to switch interfaces using MAC address restrictions.

### Topics Covered
- Port Security Configuration
- MAC Address Learning
- Sticky MAC Addresses
- Maximum MAC Address Limit
- Security Violation Modes
- Port Security Aging
- Access Port Security
- Trunk Port Security

## 2. Network Topology

![Port Security Topology](images/topology.png)

**Network:** `192.168.1.0/24`

| Device | IP Address |
|---|---|
| PC0 | 192.168.1.1 |
| PC1 | 192.168.1.2 |
| PC2 | 192.168.1.3 |
| PC3 | 192.168.1.4 |
| Router0 | 192.168.1.254 |

External devices are connected for testing unauthorized device access.

## 3. Cable Connections

| Connection | Cable Type | Purpose |
|---|---|---|
| PCs → SW0 | Copper Straight-Through | End-device connectivity |
| External Devices → SW0 | Copper Straight-Through | Security testing |
| SW0 → SW1 | Copper Cross-Over | Switch-to-switch trunk |
| SW1 → Router0 | Copper Straight-Through | Router connectivity |

## 4. Configuration

### SW0 — Access Port Security

Port Security is enabled on four access interfaces.

| Interface | Port Mode | Violation Mode | Aging Time |
|---|---|---|---|
| Fa0/1 | Access | Shutdown (Default) | 30 min |
| Fa0/2 | Access | Protect | 30 min |
| Fa0/3 | Access | Protect | 30 min |
| Fa0/4 | Access | Shutdown (Default) | 30 min |
| Fa0/5 | Trunk | Not configured | — |

**Configuration:**

```cisco
enable
configure terminal

interface range fa0/1 - 4
 switchport mode access
 switchport port-security
 switchport port-security aging time 30
exit

interface range fa0/2 - 3
 switchport port-security violation protect
exit

interface fa0/5
 switchport mode trunk
exit

end
write memory
```

### SW1 — Sticky MAC Port Security

Port Security is configured on the trunk interface connecting SW1 to SW0.

| Setting | Value |
|---|---|
| Interface | Fa0/1 |
| Port Mode | Trunk |
| Maximum MAC Addresses | 5 |
| MAC Learning | Sticky |
| Violation Mode | Restrict |

Five sticky MAC addresses were learned and added to the running configuration.

**Configuration:**

```cisco
enable
configure terminal

interface fa0/1
 switchport mode trunk
 switchport port-security
 switchport port-security maximum 5
 switchport port-security mac-address sticky
 switchport port-security violation restrict

end
write memory
```

## 5. Port Security Violation Modes

| Mode | Behavior |
|---|---|
| Protect | Drops unauthorized frames without generating violation notifications. |
| Restrict | Drops unauthorized frames and increments the violation counter. |
| Shutdown | Places the interface into an error-disabled state. |

**Important:** Shutdown is the default violation mode when no other mode is configured.

## 6. Verification Commands

```cisco
show port-security
show port-security interface fa0/1
show port-security address
show running-config
show interfaces status
```

To recover an interface after a shutdown violation:

```cisco
configure terminal
interface fa0/1
 shutdown
 no shutdown
end
```

## 7. Testing

The lab uses external devices to test different security scenarios.

- Connect authorized devices to the secured access ports.
- Connect an unauthorized device to test security violations.
- Observe the Protect violation mode.
- Test the default Shutdown behavior.
- Verify sticky MAC address learning.
- Test the maximum MAC address limit.
- Observe the Restrict violation mode on the trunk interface.

## 8. Key Concepts Learned

- Controlling network access using MAC addresses.
- Understanding dynamic and sticky MAC address learning.
- Limiting the number of MAC addresses per interface.
- Comparing Protect, Restrict and Shutdown modes.
- Configuring port security on access and trunk interfaces.
- Verifying and troubleshooting port security.

---

**Lab Focus:** CCNA Switching — Port Security.

**Main Objective:** Understand how switches can restrict unauthorized devices from accessing the network.