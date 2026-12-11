# PSRenderer Error Codes

This document contains a list of error codes and their meanings.

It describes what happened, not how to fix it.

## Success

### `0` — Success
- Program exited without any known issues.

## Critical Errors

### `-1` — GLFW Initialization Failed
- GLFW initialization failed.

### `-2` — Window Creation Failed
- GLFW window creation failed.

### `-3` — GLEW Initialization Failed
- GLEW initialization failed.

## Initialization Errors

### `-100` — Directory Creation Failed
- Initialization failed.
- Could not create the required directory.

### `-101` — File Creation Failed
- Initialization failed.
- Could not create the required file.

### `-102` — File Cleanup Failed
- Initialization failed.
- Could not delete the created temporary files.

### `-103` — Configuration Loading Failed
- Initialization failed.
- Could not load the renderer configuration file.