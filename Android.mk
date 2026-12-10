
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
    LOCAL_MODULE := DzzWheel32
else ifeq ($(TARGET_ARCH_ABI),arm64-v8a)
    LOCAL_MODULE := DzzWheel64
else
    $(error Unsupported ABI: $(TARGET_ARCH_ABI))
endif

LOCAL_SRC_FILES := \
    src/main.cpp \
    src/config.cpp

LOCAL_CPPFLAGS := -std=c++17
LOCAL_CPP_FEATURES := exceptions rtti

LOCAL_LDLIBS := -llog

include $(BUILD_SHARED_LIBRARY)
