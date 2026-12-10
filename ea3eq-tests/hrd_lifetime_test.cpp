// EA3EQ: reproduce el patron de HRDMessage (Transceiver/HRDTransceiver.cpp).
// operator new rellena la cabecera y luego "new" inicia la vida del objeto.
// Con -flifetime-dse (por defecto en GCC) el compilador puede borrar esa cabecera.
// Sale con 0 si la cabecera llega intacta, 1 si no.
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>

struct Msg
{
  static void * operator new (size_t size, std::u16string const& payload)
  {
    size += sizeof (char16_t) * (payload.size () + 1);
    Msg * storage (reinterpret_cast<Msg *> (new char[size]));
    storage->size_ = size;
    std::copy (payload.c_str (), payload.c_str () + payload.size () + 1, storage->payload_);
    storage->magic_1_ = magic_1_value_;
    storage->magic_2_ = magic_2_value_;
    storage->checksum_ = 0;
    return storage;
  }
  static void * operator new (size_t, std::vector<char> const& message)
  {
    return const_cast<Msg *> (reinterpret_cast<Msg const *> (message.data ()));
  }
  void operator delete (void * p, size_t) { delete [] reinterpret_cast<char *> (p); }

  uint32_t size_;
  int32_t magic_1_;
  int32_t magic_2_;
  int32_t checksum_;
  char16_t payload_[1];

  static int32_t constexpr magic_1_value_ = 0x1234ABCD;
  static int32_t constexpr magic_2_value_ = (int32_t)0xABCD1234;
};

__attribute__((noinline)) std::vector<char> send (std::u16string const& s)
{
  Msg * m = new (s) Msg;                         // como write_to_port(new (string) HRDMessage)
  std::vector<char> wire (reinterpret_cast<char *> (m), reinterpret_cast<char *> (m) + m->size_);
  delete m;
  return wire;
}

__attribute__((noinline)) int check (std::vector<char> const& wire)
{
  Msg const * r {new (wire) Msg};                // como la lectura de la respuesta
  if (r->magic_1_value_ != r->magic_1_ || r->magic_2_value_ != r->magic_2_) return 1;
  if (r->size_ != wire.size ()) return 1;
  return 0;
}

int main ()
{
  std::vector<char> w = send (u"get frequency");
  uint32_t sz; int32_t m1, m2;
  std::memcpy (&sz, w.data (), 4); std::memcpy (&m1, w.data () + 4, 4); std::memcpy (&m2, w.data () + 8, 4);
  std::printf ("cabecera enviada: size=%u magic1=%08X magic2=%08X (esperado %08X %08X)\n",
               sz, (unsigned)m1, (unsigned)m2, (unsigned)Msg::magic_1_value_, (unsigned)Msg::magic_2_value_);
  int bad = (m1 != Msg::magic_1_value_ || m2 != Msg::magic_2_value_) ? 1 : check (w);
  std::puts (bad ? "RESULTADO: CABECERA ROTA" : "RESULTADO: OK");
  return bad;
}
