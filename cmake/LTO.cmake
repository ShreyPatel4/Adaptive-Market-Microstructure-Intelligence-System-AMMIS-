include_guard(GLOBAL)

include(CheckIPOSupported)

function(ammis_enable_lto)
  check_ipo_supported(RESULT supported OUTPUT error)
  if(supported)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON CACHE BOOL "" FORCE)
  else()
    message(WARNING "IPO/LTO is not supported: ${error}")
  endif()
endfunction()
