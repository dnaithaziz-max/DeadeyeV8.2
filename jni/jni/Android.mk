LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := Deadeye
LOCAL_SRC_FILES := main.cpp $(notdir $(wildcard $(LOCAL_PATH)/logger.cpp $(LOCAL_PATH)/config.cpp))
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_LDLIBS := -llog
include $(BUILD_SHARED_LIBRARY)
