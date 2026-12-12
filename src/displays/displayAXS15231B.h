#ifndef displayAXS15231B_h
#define displayAXS15231B_h

#include "Arduino.h"
#include <Adafruit_GFX.h>
#include "axs15231b/AXS15231B_Canvas.h"
#include "fonts/bootlogo99x64.h"
#include "fonts/dsfont70.h"

typedef GFXcanvas16 Canvas;
typedef AXS15231B_Canvas yoDisplay;

#include "tools/commongfx.h"

#if __has_include("conf/displayAXS15231B_640conf_custom.h")
  #include "conf/displayAXS15231B_640conf_custom.h"
#else
  #include "conf/displayAXS15231B_640conf.h"
#endif

#endif
