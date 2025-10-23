include_guard(GLOBAL)

function(ammis_configure_sanitizers)
  if(NOT AMMIS_ENABLE_SANITIZERS)
    return()
  endif()

  if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    message(WARNING "Sanitizers are currently supported only with GCC and Clang")
    return()
  endif()

  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endfunction()
