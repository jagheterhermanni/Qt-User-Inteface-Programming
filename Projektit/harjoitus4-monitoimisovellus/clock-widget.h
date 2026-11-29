#ifndef CLOCK_WIDGET_H
#define CLOCK_WIDGET_H

#endif // CLOCK_WIDGET_H

#include <QOpenGLWidget>
#include <QPainter>
#include <QTime>
#include <QTimer>

// Claude AI helped to create this file for drawing the analog clock
// Analog clock drawn on an OpenGL surface
class ClockWidget : public QOpenGLWidget {
    public:
        explicit ClockWidget(QWidget *parent = nullptr) : QOpenGLWidget(parent) {
            auto *timer = new QTimer(this);
            connect(timer, &QTimer::timeout, this, [this]() { update(); });
            timer->start(30); // ~30 fps, so the second hand sweeps smoothly
        }

    protected:
        void paintGL() override {
            QPainter p(this);
            p.setRenderHint(QPainter::Antialiasing);
            p.fillRect(rect(), palette().window());

            int side = qMin(width(), height());
            p.translate(width() / 2.0, height() / 2.0);
            p.scale(side / 200.0, side / 200.0); // work in a -100..100 coordinate system
            // Face
            p.setPen(QPen(Qt::black, 4));
            p.setBrush(Qt::white);
            p.drawEllipse(QPointF(0, 0), 95, 95);
            // 60 tick marks, longer and thicker every 5th
            for (int i = 0; i < 60; ++i) {
                p.save();
                p.rotate(i * 6);
                bool big = (i % 5 == 0);
                p.setPen(QPen(Qt::black, big ? 3 : 1));
                p.drawLine(0, -88, 0, big ? -76 : -82);
                p.restore();
            }

            // Hands (angle 0 = pointing at 12)
            auto hand = [&](double angle, double length, double w, const QColor &color) {
                p.save();
                p.rotate(angle);
                p.setPen(QPen(color, w, Qt::SolidLine, Qt::RoundCap));
                p.drawLine(0, 0, 0, -length);
                p.restore();
            };

            QTime t = QTime::currentTime();
            double s = t.second() + t.msec() / 1000.0;
            double m = t.minute() + s / 60.0;
            double h = (t.hour() % 12) + m / 60.0;

            hand(h * 30, 50, 6, Qt::black); // 30 degrees per hour
            hand(m * 6,  75, 4, Qt::black); // 6 degrees per minute
            hand(s * 6,  82, 2, Qt::red); // 6 degrees per second

            p.setPen(Qt::NoPen);
            p.setBrush(Qt::black);
            p.drawEllipse(QPointF(0, 0), 5, 5); // center cap
        }
};