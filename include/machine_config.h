#ifndef VM_MACHINE_CONFIG_H
#define VM_MACHINE_CONFIG_H

#include <stddef.h>

#define VM_MACHINE_NAME_MAX 128
#define VM_MACHINE_PATH_MAX 1024
#define VM_MACHINE_ICON_MAX 32
#define VM_MACHINE_SWITCH_HOST_MAX 256
#define VM_MACHINE_MAC_MAX 32
#define VM_MACHINE_MAX_STORAGE 8
#define VM_MACHINE_MAX_NICS 8

typedef struct vm_storage_device {
    char type[16];
    char bus[16];
    unsigned controller;
    char unit[16];
    char image[VM_MACHINE_PATH_MAX];
} vm_storage_device_t;

typedef struct vm_network_device {
    char model[32];
    char mac[VM_MACHINE_MAC_MAX];
    char transport[32];
    char remote[VM_MACHINE_SWITCH_HOST_MAX];
    unsigned dstport;
    unsigned vni;
    int connected;
} vm_network_device_t;

typedef struct vm_machine_config {
    char name[VM_MACHINE_NAME_MAX];
    char architecture[16];
    unsigned memory_mb;
    char icon[VM_MACHINE_ICON_MAX];
    char bios[VM_MACHINE_PATH_MAX];

    /* Compatibility view consumed by the current runners. */
    char ide0_master[VM_MACHINE_PATH_MAX];
    char ide0_slave[VM_MACHINE_PATH_MAX];
    char ide1_master[VM_MACHINE_PATH_MAX];
    char ide1_slave[VM_MACHINE_PATH_MAX];
    char switch_host[VM_MACHINE_SWITCH_HOST_MAX];
    unsigned switch_port;
    char mac[VM_MACHINE_MAC_MAX];

    /* Hardware collection model introduced by VM Manager 0.0.4. */
    unsigned cpu_count;
    int management_enabled;
    char management_bind[64];
    unsigned management_port;
    int vnc_enabled;
    char vnc_bind[64];
    unsigned vnc_port;
    char video_controller[32];
    unsigned storage_count;
    vm_storage_device_t storage[VM_MACHINE_MAX_STORAGE];
    unsigned nic_count;
    vm_network_device_t nics[VM_MACHINE_MAX_NICS];
} vm_machine_config_t;

void vm_machine_config_defaults(vm_machine_config_t *cfg);
void vm_machine_config_sync_devices(vm_machine_config_t *cfg);
int vm_machine_config_load(const char *path, vm_machine_config_t *cfg,
                             char *error, size_t error_size);
int vm_machine_config_save(const char *path, const vm_machine_config_t *cfg,
                             char *error, size_t error_size);

#endif
