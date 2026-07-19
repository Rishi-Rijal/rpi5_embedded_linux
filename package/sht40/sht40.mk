SHT40_VERSION = 1.0
SHT40_SITE = $(TOPDIR)/package/sht40/src
SHT40_SITE_METHOD = local

define SHT40_BUILD_CMDS
    $(TARGET_CC) $(TARGET_CFLAGS) \
        -o $(@D)/sht40 $(TOPDIR)/package/sht40/src/sht40.c
endef

define SHT40_INSTALL_TARGET_CMDS
    $(INSTALL) -D -m 0755 $(@D)/sht40 $(TARGET_DIR)/usr/bin/sht40
    $(INSTALL) -D -m 0755 $(TOPDIR)/package/sht40/src/monitor.sh $(TARGET_DIR)/usr/bin/sht40-monitor
endef

$(eval $(generic-package))

