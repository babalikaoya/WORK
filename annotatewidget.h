#ifndef ANNOTATEWIDGET_H
#define ANNOTATEWIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QListWidget>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QList>
#include <QRectF>
#include <QStack>

class ImageViewer;
class AnnotationRectItem;

namespace Ui { class AnnotateWidget; }

// 标注框数据
struct SimpleBox {
    int categoryId = 0;
    QRectF rect;
};

// 撤销/重做命令
struct UndoCommand {
    enum Type { AddBox, DeleteBox, ModifyBox, ChangeCategory };
    Type type;
    int boxIndex;
    int oldCategoryId;
    int newCategoryId;
    QRectF oldRect;
    QRectF newRect;
};

class AnnotateWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AnnotateWidget(QWidget *parent = nullptr);
    ~AnnotateWidget();
    ImageViewer* imageViewer() const;

private slots:
    void on_btnOpenFolder_clicked();
    void on_btnImportImages_clicked();
    void on_listImages_currentRowChanged(int row);
    void on_btnPrev_clicked();
    void on_btnNext_clicked();
    void on_btnDrawMode_clicked();
    void on_btnEditMode_clicked();
    void on_btnBrowseMode_clicked();
    void on_btnDeleteBox_clicked();
    void on_btnUndo_clicked();
    void on_btnRedo_clicked();
    void on_btnAddClass_clicked();
    void on_btnDeleteClass_clicked();
    void on_comboClass_currentIndexChanged(int index);
    void on_btnExportYOLO_clicked();
    void on_btnSave_clicked();

    void onViewerBoxCreated(const QPointF &start, const QPointF &end, int categoryId);
    void onViewerBoxModified(int boxIndex, const QRectF &newRect);
    void onViewerBoxSelected(int boxIndex);

private:
    Ui::AnnotateWidget *ui;
    ImageViewer *m_viewer;

    // 文件夹模式
    QString m_folderPath;
    QStringList m_imageFiles;
    int m_currentIndex = -1;
    void keyPressEvent(QKeyEvent *event) override;

    // 类别
    QStringList m_categories;
    int m_currentCategoryId = 0;

    // 标注框
    QList<SimpleBox> m_boxes;
    int m_selectedBoxIndex = -1;

    // 撤销/重做
    QStack<UndoCommand> m_undoStack;
    QStack<UndoCommand> m_redoStack;
    static const int MAX_UNDO = 80;

    // 导出
    double m_trainRatio = 0.8;

    void openFolder(const QString &path);
    void loadImage(int index);
    void drawBoxes();
    QString currentImagePath() const;
    QString currentTxtPath() const;
    void loadAnnotationsFromTxt();
    void saveAnnotationsToTxt();
    void refreshClassList();
    void refreshAnnotationTable();
    void updateFilenameLabel();
    void updateUndoButtons();

    // 撤销核心
    void pushUndo(const UndoCommand &cmd);
    void executeUndo(const UndoCommand &cmd);
    void executeRedo(const UndoCommand &cmd);
};

#endif
