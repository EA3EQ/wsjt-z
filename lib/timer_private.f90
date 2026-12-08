module timer_private
  ! EA3EQ: sustituye al bloque COMMON /timer_private/ de timer_common.inc.
  ! GCC 16 en MinGW genera ".tls_common" para un COMMON threadprivate y el
  ! ensamblador de Windows no lo admite; como variables de modulo funciona igual.
  implicit none
  integer :: level = 0
  integer :: onlevel(0:10) = 0
  !$omp threadprivate(level, onlevel)
end module timer_private
