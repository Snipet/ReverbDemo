#include "Theme.h"

Theme::Theme() { createDefault(); }

Theme::~Theme() {

}

void Theme::createDefault() {
  background = Color(0xff505050);
  background2 = Color(0xfff3f3f3);
  viewport1 = Color(0xffff0000);
}