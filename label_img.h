#ifndef LABEL_IMG_H
#define LABEL_IMG_H

#include <QObject>
#include <QLabel>
#include <QImage>
#include <QMouseEvent>
#include <QWheelEvent>
#include <fstream>

struct ObjectLabelingBox
{
    int     label;
    QRectF  box;

    // Optional pose keypoint (normalized image coordinates), saved to <image>_pose.txt
    bool    hasPoint = false;
    QPointF point;

    // Full-frame box that only carries a keypoint (e.g. a direction point on an image
    // without a regular box). It is not written to the regular YOLO .txt label and is
    // ignored by box hit-testing, so it never blocks drawing or dragging other boxes.
    bool    poseOnly = false;
};

class label_img : public QLabel
{
    Q_OBJECT
public:
    label_img(QWidget *parent = nullptr);

    void mouseMoveEvent(QMouseEvent *ev);
    void mousePressEvent(QMouseEvent *ev);
    void mouseReleaseEvent(QMouseEvent *ev);

    void setFocusedObjectBoxLabel(QPointF point, int newLabel);

    QVector<QColor> m_drawObjectBoxColor;
    QStringList     m_objList;

    int m_uiX;
    int m_uiY;

    int m_imgX;
    int m_imgY;

    bool m_bLabelingStarted;
    bool m_bVisualizeClassName;

    static  QColor BOX_COLORS[10];

    QVector <ObjectLabelingBox>     m_objBoundingBoxes;

    void init();
    void openImage(const QString &, bool& ret);
    void showImage();

    void loadLabelData(const QString & );
    bool loadPoseData(const QString & );

    // Pose keypoint editing (Shift+Left click / Shift+Right click)
    void setPointAt(QPointF point);
    bool removePointAt(QPointF point);

    // YOLO-pose text format: "cls cx cy w h px py v" (one keypoint per box).
    // formatPoseLabels returns an empty string when no box has a keypoint.
    static QString formatPoseLabels(const QVector<ObjectLabelingBox> &boxes);
    static QVector<ObjectLabelingBox> parsePoseLabels(const QString &text);

    void setFocusObjectLabel(int);
    void setContrastGamma(float);

    bool isOpened();

    void clearAllBoxes();
    void saveState();
    bool undo();
    bool redo();
    void clearUndoHistory();

    void moveBox(int boxIdx, double dx, double dy);
    void resizeBox(int boxIdx, double dw, double dh);
    int  findBoxUnderCursor(QPointF point) const;
    QImage getInputImage() const;

    void zoomIn(QPoint widgetPos);
    void zoomOut(QPoint widgetPos);
    void resetZoom();

    QRectF  getRelativeRectFromTwoPoints(QPointF , QPointF);

    QRect   cvtRelativeToAbsoluteRectInUi(QRectF);
    QPoint  cvtRelativeToAbsolutePoint(QPointF);
    QPointF cvtAbsoluteToRelativePoint(QPoint);


signals:
    void Mouse_Moved();
    void Mouse_Pressed();
    void Mouse_Release();

private:
    int             m_focusedObjectLabel;

    double m_aspectRatioWidth;
    double m_aspectRatioHeight;

    QImage m_inputImg;
    QImage m_resized_inputImg;

    QPointF m_relative_mouse_pos_in_ui;
    QPointF m_relatvie_mouse_pos_LBtnClicked_in_ui;

    unsigned char m_gammatransform_lut[256];
    QVector<QRgb> colorTable;

    static const int MAX_UNDO_HISTORY = 50;
    QVector< QVector<ObjectLabelingBox> > m_undoHistory;
    QVector< QVector<ObjectLabelingBox> > m_redoHistory;

    bool    m_bDragging;
    bool    m_bDragPending;
    int     m_dragBoxIdx;
    QPointF m_dragOffset;
    QPointF m_dragStartPos;

    double  m_zoomFactor;
    QPointF m_panOffset;
    bool    m_bPanning;
    QPoint  m_panStartWidgetPos;
    QPointF m_panStartOffset;

    void setMousePosition(int , int);
    void clampPanOffset();

    void drawCrossLine(QPainter& , QColor , int thickWidth = 3);
    void drawFocusedObjectBox(QPainter& , Qt::GlobalColor , int thickWidth = 3);
    void drawObjectBoxes(QPainter& , int thickWidth = 3);
    void drawObjectLabels(QPainter& , int thickWidth = 3, int fontPixelSize = 14, int xMargin = 5, int yMargin = 2);
    void drawPosePoints(QPainter& , int thickWidth = 3);
    int  findPoseOnlyBox() const;
    void translateBox(int boxIdx, double newX, double newY);
    void gammaTransform(QImage& image);
    bool removeFocusedObjectBox(QPointF);

protected:
    void wheelEvent(QWheelEvent *ev) override;
};

#endif // LABEL_IMG_H
