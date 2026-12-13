# This module uses the real playerbot registry rather than guessing from sessions.
if(NOT MOD_PLAYERBOTS_FOUND)
  message(FATAL_ERROR "mod-ambient-bot-stories requires mod-playerbots in the Playerbot core")
endif()

# Optional acceleration for this project's isolated Windows compatibility build.
# Keep this off by default when the module is installed in another server tree.
option(AMBIENT_TEST_MODULE_PCH "Precompile shared playerbot headers for the isolated test build" OFF)
if(AMBIENT_TEST_MODULE_PCH)
  target_precompile_headers(modules PRIVATE
    "${CMAKE_SOURCE_DIR}/modules/mod-playerbots/src/Script/Playerbots.h")
endif()

