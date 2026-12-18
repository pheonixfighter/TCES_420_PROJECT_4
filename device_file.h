/**
 * @file device_file.h
 * @author Robert Cromer
 * @brief 
 * @version 0.1
 * @date 2026-12-17
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef DEVICE_FILE_H_
#define DEVICE_FILE_H_

#include <linux/compiler.h>

__must_check int register_device(void);
void unregister_device(void);

#endif
