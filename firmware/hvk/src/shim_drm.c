/*
 * 93
 * shim_drm.c — the DRM probe's mechanism. Raw ioctl against the
 * kernel UAPI header (<drm/drm.h>, the published interface), so
 * the shim carries no libdrm dependency in either build.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Anno V:xii e.n. — Method of Science, Aim of Religion.
 */

#include "shim_drm.h"

#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <drm/drm.h>

int hvk_drm_probe_node(const char *path, hvk_drm_probe *out)
{
    struct drm_version ver;
    char namebuf[64];
    int fd;

    memset(out, 0, sizeof *out);
    memset(&ver, 0, sizeof ver);
    memset(namebuf, 0, sizeof namebuf);

    fd = open(path, O_RDWR);
    if (fd < 0)
        return -1;

    /* MECHANISM: DRM_IOCTL_VERSION is a two-pass contract — call
     * with name_len 0 to learn the length, then again with a
     * buffer. The seat does both passes properly. */
    ver.name_len = 0;
    if (ioctl(fd, DRM_IOCTL_VERSION, &ver) != 0) {
        close(fd);
        return 0; /* opened, but did not answer as DRM */
    }
    ver.name = namebuf;
    ver.name_len = (int)sizeof namebuf - 1;
    if (ioctl(fd, DRM_IOCTL_VERSION, &ver) != 0) {
        close(fd);
        return 0;
    }
    close(fd);

    out->present = 1;
    {
        size_t nl = strlen(namebuf);
        if (nl > sizeof out->name - 1)
            nl = sizeof out->name - 1;
        memcpy(out->name, namebuf, nl);
        out->name[nl] = '\0';
    }
    out->version_major = (uint32_t)ver.version_major;
    out->version_minor = (uint32_t)ver.version_minor;
    out->version_patchlevel = (uint32_t)ver.version_patchlevel;
    return 0;
}

/* 93 — Live, Love, and let Love, Live. */
