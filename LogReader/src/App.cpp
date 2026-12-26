#include "App.hpp"

App::App(QObject* parent) :
    QObject(parent)
{
    logLoader.moveToThread(&worker);
    connect(&logLoader, &LogLoader::progress, this, &App::onProgress);
    connect(&logLoader, &LogLoader::finished, this, &App::onLoaded);
    connect(this, &App::startLoad, &logLoader, &LogLoader::load);
    worker.start();
}

App::~App() {
    worker.quit();
    worker.wait();
}

uint8_t App::progress() const {
    return m_progress;
}

TopicTreeModel* App::topicModel() {
    return &m_topicModel;
}

void App::openFile(const QUrl& path) {
    QString str_path = path.toLocalFile();
    emit startLoad(str_path);
}

void App::onProgress(LogLoader::Status status) {
    switch (status) {
        case LogLoader::Status::Opened:
            m_progress = 25;
            break;
        case LogLoader::Status::OpenFailed:
            m_progress = 0;
            console.log("File not loaded");
            break;
        case LogLoader::Status::Reading:
            m_progress = 50;
            break;
        case LogLoader::Status::Parsed:
            m_progress = 75;
            break;
        case LogLoader::Status::ParsingError:
            console.log("Parsing error");
            break;
        case LogLoader::Status::Finished:
            m_progress = 100;
            break;
        case LogLoader::Status::FatalError:
            m_progress = 0;
            console.log("Fatal error");
            break;
        default:
            m_progress = static_cast<uint8_t>(status);
            console.log("Dropped to default with status: ", m_progress);
            break;
    }

    emit progressChanged(m_progress);
}

void App::onLoaded(std::shared_ptr<ulog_cpp::DataContainer> dCont) {
    dataCache.setDataContainer(dCont);
    topicModel->setDataContainer(dCont);
}

