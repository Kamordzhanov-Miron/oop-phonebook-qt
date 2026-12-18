#include "Contact.h"

Contact::Contact() : id(0), birth_year(0), birth_month(0), birth_day(0) {}

Contact::Contact(int id, const std::string& fn, const std::string& ln, const std::string& mn,
                 const std::string& addr, int y, int m, int d, const std::string& em)
    : id(id), first_name(fn), last_name(ln), middle_name(mn), address(addr),
      birth_year(y), birth_month(m), birth_day(d), email(em) {}