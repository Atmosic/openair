# Copyright (c) 2025-2026 Atmosic
#
# SPDX-License-Identifier: LicenseRef-Atmosic

cmake_minimum_required(VERSION 3.20.1)

# Devicetree bindings used by the TagSDK Zephyr port (e.g. battery level table)
set(TAGSDK_DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../../../vendor/TagSDK/example/tag_demo_zephyr)
if(EXISTS ${TAGSDK_DTS_ROOT}/dts/bindings)
  list(APPEND DTS_ROOT ${TAGSDK_DTS_ROOT})
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(multimode_consumer_tag)

target_sources(app PRIVATE
  src/main.c
)

add_subdirectory(src/platform)
add_subdirectory_ifdef(CONFIG_AT_CMD_TAG_SET src/at_cmd)
