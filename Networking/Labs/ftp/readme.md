# Cisco IOS Upgrade Using FTP/TFTP

## Overview

This lab focuses on upgrading a Cisco router's IOS image using FTP or TFTP.

The objective is to transfer a new IOS image to the router's flash memory, configure the router to boot using the new image, and verify the upgrade.

## Topology

![IOS Upgrade Topology](images/topology.png)

## IP Addressing

| Device | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| Server0 | FastEthernet0 | 192.168.1.1 | 255.255.255.0 |
| Router0 | G0/0 | 192.168.1.254 | 255.255.255.0 |
| Router0 | G0/1 | 10.0.1.1 | 255.255.255.252 |
| Router1 | G0/0 | 10.0.1.2 | 255.255.255.252 |

## 1. Configure Connectivity

### Router0

```cisco
interface GigabitEthernet0/0
 ip address 192.168.1.254 255.255.255.0
 no shutdown

interface GigabitEthernet0/1
 ip address 10.0.1.1 255.255.255.252
 no shutdown

ip route 0.0.0.0 0.0.0.0 10.0.1.2
```

### Router1

```cisco
interface GigabitEthernet0/0
 ip address 10.0.1.2 255.255.255.252
 no shutdown

ip route 0.0.0.0 0.0.0.0 10.0.1.1
```

## 2. Prepare FTP Access

Configure FTP credentials on the router:

```cisco
ip ftp username ccna
ip ftp password test
```

## 3. Check the Current IOS Version and Flash

Before upgrading, check the installed IOS version and available flash storage.

```cisco
show version
show flash:
```

- `show version` displays the current IOS version and system information.
- `show flash:` displays the files stored in flash memory.

## 4. Remove the Old IOS Image

If necessary, remove the old IOS image to free up flash storage.

```cisco
delete flash:<old-ios-image>
```

**Important:** Make sure the new image is available and that you have enough storage before deleting the existing IOS image. Ideally, keep a working backup until the upgrade is verified.

## 5. Transfer the New IOS Image

Two possible methods:

**FTP:**

```cisco
copy ftp: flash:
```

**TFTP:**

```cisco
copy tftp: flash:
```

Follow the prompts to enter the server IP address and IOS image filename.

The new image used in this lab was:

```text
c2900-universalk9-mz.SPA.155-3.M4a.bin
```

## 6. Configure the Boot System

Tell the router to boot using the new IOS image.

```cisco
configure terminal
boot system flash:c2900-universalk9-mz.SPA.155-3.M4a.bin
end
```

## 7. Save and Reload

Save the configuration before restarting the router.

```cisco
write memory
reload
```

The router restarts and loads the configured IOS image.

## 8. Verify the Upgrade

After the router has restarted:

```cisco
show version
show flash:
show running-config
```

Verify that the router is running the expected IOS version and that the new image is present in flash memory.

## Key Concepts

- Cisco IOS image management
- IOS version verification
- Flash memory management
- FTP and TFTP file transfers
- Boot system configuration
- Configuration persistence
- Router reload and IOS verification