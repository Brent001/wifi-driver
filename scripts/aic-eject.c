/* Find the AIC 0xa69c:0x5721 mass-storage volume and send SCSI START STOP UNIT
 * with LOEJ=1, START=0. This is the USB eject operation used to expose the
 * adapter's AIC firmware-loader interface. Run as root. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <scsi/sg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

static int read_trimmed(const char *path, char *out, size_t cap) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    ssize_t n = read(fd, out, cap - 1);
    close(fd);
    if (n <= 0) return -1;
    while (n > 0 && (out[n-1] == '\n' || out[n-1] == '\r' || out[n-1] == ' ')) n--;
    out[n] = '\0';
    return 0;
}

static int is_aic_storage(const char *block) {
    char path[PATH_MAX], value[64];
    if (snprintf(path, sizeof(path), "/sys/block/%s/device", block) >= (int)sizeof(path)) return 0;
    char resolved[PATH_MAX];
    if (!realpath(path, resolved)) return 0;
    for (;;) {
        char p[PATH_MAX];
        if (snprintf(p, sizeof(p), "%s/idVendor", resolved) < (int)sizeof(p) &&
            read_trimmed(p, value, sizeof(value)) == 0 && strcmp(value, "a69c") == 0) {
            if (snprintf(p, sizeof(p), "%s/idProduct", resolved) < (int)sizeof(p) &&
                read_trimmed(p, value, sizeof(value)) == 0 && strcmp(value, "5721") == 0) return 1;
        }
        char *slash = strrchr(resolved, '/');
        if (!slash || slash == resolved) break;
        *slash = '\0';
    }
    return 0;
}

static int eject_block(const char *block) {
    char dev[PATH_MAX];
    if (snprintf(dev, sizeof(dev), "/dev/%s", block) >= (int)sizeof(dev)) return -1;
    int fd = open(dev, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) { perror(dev); return -1; }
    unsigned char cdb[6] = {0x1b, 0, 0, 0, 0x02, 0};
    unsigned char sense[64] = {0};
    sg_io_hdr_t io;
    memset(&io, 0, sizeof(io));
    io.interface_id = 'S';
    io.dxfer_direction = SG_DXFER_NONE;
    io.cmd_len = sizeof(cdb);
    io.mx_sb_len = sizeof(sense);
    io.cmdp = cdb;
    io.sbp = sense;
    io.timeout = 20000;
    int rc = ioctl(fd, SG_IO, &io);
    if (rc < 0) perror("SG_IO eject");
    else if ((io.info & SG_INFO_OK_MASK) != SG_INFO_OK) {
        fprintf(stderr, "SCSI eject returned status=0x%x host=0x%x driver=0x%x\n", io.status, io.host_status, io.driver_status);
        rc = -1;
    }
    close(fd);
    return rc;
}

int main(void) {
    DIR *dir = opendir("/sys/block");
    if (!dir) { perror("/sys/block"); return 2; }
    struct dirent *ent;
    int found = 0;
    while ((ent = readdir(dir)) != NULL) {
        if (strncmp(ent->d_name, "sd", 2) != 0 && strncmp(ent->d_name, "sr", 2) != 0) continue;
        if (!is_aic_storage(ent->d_name)) continue;
        found = 1;
        printf("Ejecting COMFAST/AIC storage device /dev/%s ...\n", ent->d_name);
        int rc = eject_block(ent->d_name);
        closedir(dir);
        if (rc == 0) {
            puts("Eject command sent. Wait a few seconds for USB re-enumeration.");
            return 0;
        }
        return 3;
    }
    closedir(dir);
    if (!found) fprintf(stderr, "No a69c:5721 mass-storage block device found. Unplug and reconnect the adapter, then try again.\n");
    return 1;
}
