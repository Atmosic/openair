# Copyright (c) 2026 Atmosic
#
# SPDX-License-Identifier: LicenseRef-Atmosic

# This is a wrapper module for the Samsung TagSDK.
# The actual TagSDK sources are in vendor/TagSDK.

if(CONFIG_ATM_STF)
  set(TAGSDK_PATH ${ZEPHYR_OPENAIR_MODULE_DIR}/../vendor/TagSDK)
  set(TAGSDK_PORT ${TAGSDK_PATH}/port/zephyr)

  # The upstream Zephyr ProjectConfig.h maps Kconfig to the TagSDK options.
  zephyr_include_directories(
    ${TAGSDK_PATH}/inc
    ${TAGSDK_PATH}/conf
    ${TAGSDK_PATH}/example/tag_demo_zephyr
    ${TAGSDK_PATH}/port/inc
    ${TAGSDK_PORT}
  )

  zephyr_library_named(tagsdk)

  # Suppress warnings from TagSDK vendor code
  zephyr_library_compile_options(-w)

  zephyr_library_compile_definitions(
    MBEDTLS_ALLOW_PRIVATE_ACCESS
    mbedtls_sha256_ret=mbedtls_sha256
  )

  zephyr_library_sources(
    ${TAGSDK_PORT}/PortAccelerometer.c
    ${TAGSDK_PORT}/PortAccelerometerTestMode.c
    ${TAGSDK_PORT}/PortBattery.c
    ${TAGSDK_PORT}/PortBle.c
    ${TAGSDK_PORT}/PortButton.c
    ${TAGSDK_PORT}/PortBuzzerControl.c
    ${TAGSDK_PORT}/PortDebug.c
    ${TAGSDK_PORT}/PortEncryption.c
    ${TAGSDK_PORT}/PortFwUpdate.c
    ${TAGSDK_PORT}/PortLedBlink.c
    ${TAGSDK_PORT}/PortNFC.c
    ${TAGSDK_PORT}/PortNV.c
    ${TAGSDK_PORT}/PortOs.c
    ${TAGSDK_PORT}/PortRandom.c
    ${TAGSDK_PORT}/PortSleep.c
    ${TAGSDK_PORT}/PortSystem.c
    ${TAGSDK_PORT}/PortTime.c
    ${TAGSDK_PORT}/PortUwb.c
    ${TAGSDK_PATH}/src/TagAccelerometer.c
    ${TAGSDK_PATH}/src/TagAuthService.c
    ${TAGSDK_PATH}/src/TagBleCallback.c
    ${TAGSDK_PATH}/src/TagBleCharacteristic.c
    ${TAGSDK_PATH}/src/TagBtnCallback.c
    ${TAGSDK_PATH}/src/TagControlService.c
    ${TAGSDK_PATH}/src/TagCore.c
    ${TAGSDK_PATH}/src/TagFwUpdate.c
    ${TAGSDK_PATH}/src/TagInterop.c
    ${TAGSDK_PATH}/src/TagLedBlink.c
    ${TAGSDK_PATH}/src/TagLogManager.c
    ${TAGSDK_PATH}/src/TagMovementMode.c
    ${TAGSDK_PATH}/src/TagNFC.c
    ${TAGSDK_PATH}/src/TagNV.c
    ${TAGSDK_PATH}/src/TagOnboardingService.c
    ${TAGSDK_PATH}/src/TagSecurityAuthentication.c
    ${TAGSDK_PATH}/src/TagSecurityCrypto.c
    ${TAGSDK_PATH}/src/TagSoundPlayer.c
    ${TAGSDK_PATH}/src/TagUtil.c
  )

  zephyr_library_sources_ifdef(CONFIG_TAG_CONFIG_AUTOMATION_TEST
    ${TAGSDK_PORT}/PortUart.c
    ${TAGSDK_PATH}/src/TagAutomationTest.c
  )
endif()
