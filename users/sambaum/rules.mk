SRC += sambaum.c

KEY_OVERRIDE_ENABLE = yes
INTROSPECTION_KEYMAP_C = key_overrides_introspection.c
CAPS_WORD_ENABLE = yes
MOUSEKEY_ENABLE = yes

# Keychron fork: RGB, NKRO, wireless and Hall Effect stay Keychron's own.
ifneq (,$(findstring keychron,$(KEYBOARD)))
  OPT_DEFS += -DSAMBAUM_KEYCHRON
else
  RGB_MATRIX_CUSTOM_USER = yes
  NKRO_ENABLE = yes
endif

ifeq ($(strip $(MCU)), atmega32u4)
  LTO_ENABLE = yes
  SPACE_CADET_ENABLE = no
endif
