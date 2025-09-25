#include "drawing.h"
#include <math.h>
#include <raylib.h>

void DrawDottedLine(int startX, int startY, int endX, int endY, float dotSize,
                    float gapSize, Color color) {
  float distance = sqrt((endX - startX) * (endX - startX) +
                        (endY - startY) * (endY - startY));
  float dx = (endX - startX) / distance;
  float dy = (endY - startY) / distance;

  float segmentLength = dotSize + gapSize;
  int segments = distance / segmentLength;

  for (int i = 0; i < segments; i++) {
    float x1 = startX + dx * (i * segmentLength);
    float y1 = startY + dy * (i * segmentLength);
    float x2 = startX + dx * (i * segmentLength + dotSize);
    float y2 = startY + dy * (i * segmentLength + dotSize);

    DrawLine(x1, y1, x2, y2, color);
  }
}
