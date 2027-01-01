#pragma once

#include <QtGui/QPainter>
#include <QtSvg/QSvgRenderer>

// The shell can place an icon on any surface, independent of the OS theme.
inline void paintAppIcon(QPainter& painter, QSvgRenderer& artwork, int size, bool creamGlyph) {
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(creamGlyph ? QColor("#102448") : QColor("#F8F1DC"));
    const QRectF tile(0, 0, size, size);
    painter.drawRoundedRect(tile, size * 0.22, size * 0.22);
    const auto inset = size * 0.045;
    artwork.render(&painter, tile.adjusted(inset, inset, -inset, -inset));
}
