include $(TOPDIR)/rules.mk

PKG_NAME := esp_control
PKG_RELEASE := 1
PKG_VERSION := 1.0.0

include $(INCLUDE_DIR)/package.mk

define Package/esp_control
	CATEGORY:=Network
	TITLE:=Esp ubus control
	DEPENDS:=+libubus +libubox +libblobmsg_json +libjson-c +libserialport
endef

define Package/esp_control/description
	ESP control of devices, led actions and dht sensor actions
endef

define Package/esp_control/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/esp_control $(1)/usr/bin

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_DATA) files/esp_control.init $(1)/etc/init.d/esp_control
endef

$(eval $(call BuildPackage,esp_control))