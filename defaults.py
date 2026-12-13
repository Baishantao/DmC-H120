# SPDX-License-Identifier: GPL-2.0-or-later
# DmC-PC dmc_launcher.pyw defaults, extracted 2026-12-13
DMC_ENV = {
    'BB_SKIP_GAME_CHECK': '1', 'BB_GAME_PROFILE': 'dmc', 'BB_NEO': '0',
    'BB_GAME_MENU': '0', 'BB_UPSCALER': 'off', 'BB_ANISO': '0',
    'BB_PREP_WORKERS': '0', 'BB_VK_RECORD_THREAD': '0', 'BB_VK_RECORD_THREADS': '1',
    'BB_ASYNC_SUBMIT': '0', 'BB_ASYNC_FENCES': '0',
    # As run.py on Windows (the PC memory model is Linux only).
    'BB_PREUPLOAD': '1', 'BB_GUEST_IN_PLACE': '0', 'BB_UFFD': '0', 'BB_COPY_GPU_BUFFERS': '1',
    'BB_GPU_WRITE_TWINS': '1', 'BB_GPU_WRITE_TWINS_MAX': '65536',
}

