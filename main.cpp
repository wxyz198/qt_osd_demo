#include <QApplication>
#include <QDateTime>
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QWidget>

namespace
{
    constexpr int kOsdWidth = 640;
    constexpr int kOsdHeight = 480;
    constexpr int kTimerIntervalMs = 33;  // 約 30 FPS
    constexpr int kReticleRadius = 40;
    constexpr int kReticleGap = 8;
    constexpr int kReticleLineLen = 30;
}  // namespace



class IndustrialOsdWidget : public QWidget
{
    public:
        explicit IndustrialOsdWidget(QWidget* parent = nullptr) : QWidget(parent)
        {
            // 1. 去除邊框、置頂、工具視窗屬性
            setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
            // 2. 啟用底層透明畫布
            setAttribute(Qt::WA_TranslucentBackground);
            resize(kOsdWidth, kOsdHeight);

            // 3. 定時刷新模擬即時動態數據
            timer_ = new QTimer(this);
            connect(timer_, &QTimer::timeout, this, [this]()
            {
                pitch_angle_ += 0.5;
                if (pitch_angle_ > 20.0)
                {
                    pitch_angle_ = -20.0;
                }
                update();
            });
            timer_->start(kTimerIntervalMs);
        }

    protected:
        void paintEvent(QPaintEvent* event) override
        {
            Q_UNUSED(event);
            QPainter painter(this);
            painter.setRenderHint(QPainter::Antialiasing);

            const int center_x = width() / 2;
            const int center_y = height() / 2;

            DrawCornerBrackets(&painter);
            DrawCrosshair(&painter, center_x, center_y);
            DrawArtificialHorizon(&painter, center_x, center_y);
            DrawTelemetryData(&painter);
        }

    private:
        void DrawCornerBrackets(QPainter* painter)
        {
            painter->save();
            QPen pen(QColor(0, 255, 204, 180), 2);
            painter->setPen(pen);

            constexpr int bracket_len = 24;
            constexpr int margin = 20;

            // 左上角括號
            painter->drawLine(margin, margin, margin + bracket_len, margin);
            painter->drawLine(margin, margin, margin, margin + bracket_len);
            // 右上角括號
            painter->drawLine(width() - margin, margin, width() - margin - bracket_len, margin);
            painter->drawLine(width() - margin, margin, width() - margin, margin + bracket_len);
            // 左下角括號
            painter->drawLine(margin, height() - margin, margin + bracket_len, height() - margin);
            painter->drawLine(margin, height() - margin, margin, height() - margin - bracket_len);
            // 右下角括號
            painter->drawLine(width() - margin, height() - margin, width() - margin - bracket_len, height() - margin);
            painter->drawLine(width() - margin, height() - margin, width() - margin, height() - margin - bracket_len);

            painter->restore();
        }

        void DrawCrosshair(QPainter* painter, int cx, int cy)
        {
            painter->save();
            QPen pen(QColor(0, 255, 204, 220), 1.5);
            painter->setPen(pen);

            // 中心微透圓環
            painter->drawEllipse(QPoint(cx, cy), kReticleRadius, kReticleRadius);

            // 十字刻度線（保留中心開口）
            painter->drawLine(cx - kReticleRadius - kReticleLineLen, cy, cx - kReticleGap, cy);
            painter->drawLine(cx + kReticleGap, cy, cx + kReticleRadius + kReticleLineLen, cy);
            painter->drawLine(cx, cy - kReticleRadius - kReticleLineLen, cx, cy - kReticleGap);
            painter->drawLine(cx, cy + kReticleGap, cx, cy + kReticleRadius + kReticleLineLen);

            painter->restore();
        }

        void DrawArtificialHorizon(QPainter* painter, int cx, int cy)
        {
            painter->save();
            painter->translate(cx, cy + static_cast<int>(pitch_angle_ * 2));

            QPen pen(QColor(0, 255, 204, 160), 1.5, Qt::DashLine);
            painter->setPen(pen);

            // 水平基準動態線
            painter->drawLine(-90, 0, 90, 0);

            painter->restore();
        }

        void DrawTelemetryData(QPainter* painter)
        {
            painter->save();
            QFont font = painter->font();
            font.setPixelSize(26);
            font.setBold(true);
            painter->setFont(font);

            // 半透明深色資訊底板
            QRect info_rect(30, 30, 420, 130);
            painter->setBrush(QColor(15, 20, 28, 170));
            painter->setPen(QColor(0, 255, 204, 100));
            painter->drawRoundedRect(info_rect, 12, 12);

            // 數據文字
            const QString text = QString("CAM01: REC [60 FPS]\nTEMP: 43.5°C | NPU: 88%\nPITCH: %1°")
                                 .arg(pitch_angle_, 0, 'f', 1);

            painter->setPen(QColor(0, 255, 204, 255));
            painter->drawText(info_rect.adjusted(10, 6, -10, -6), Qt::AlignLeft | Qt::AlignVCenter, text);

            painter->restore();
        }

        QTimer* timer_ = nullptr;
        double pitch_angle_ = 0.0;
};




int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    IndustrialOsdWidget osd;
    osd.show();

    return app.exec();
}