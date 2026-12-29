zephyr_library()

zephyr_library_sources_ifdef(CONFIG_PMW3610 src/pmw3610.c src/pmw3610_cpi.c
                             src/behavior_pmw3610_cpi.c)
zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)
