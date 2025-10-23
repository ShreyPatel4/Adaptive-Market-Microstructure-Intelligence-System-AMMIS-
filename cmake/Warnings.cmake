include_guard(GLOBAL)

function(ammis_set_project_warnings TARGET)
  ammis_apply_warnings(${TARGET})

  if(MSVC)
    target_compile_options(${TARGET} PRIVATE /permissive-)
  else()
    target_compile_options(${TARGET} PRIVATE
      -Wconversion
      -Wsign-conversion
      -Wshadow
      -Wnon-virtual-dtor
      -Wold-style-cast
      -Wunused
      -Woverloaded-virtual
      -Wdouble-promotion)
  endif()
endfunction()
