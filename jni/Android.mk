LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := Deadeye
LOCAL_SRC_FILES := main.cpp include/mod/logger.cpp include/mod/config.cpp
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include
LOCAL_CXXFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)
