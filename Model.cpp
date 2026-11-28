// Model.cpp: CModel 的实现


#include "pch.h"
#include "Model.h"

//添加新安江模型的头文件
#include "XinanjiangModel.h"

#include <exception>
#include <new>

STDMETHODIMP CModel::Run(CHAR* argv[])
{
    SetErrorInfo(0, nullptr);
    if (!argv || !argv[0] || !argv[0][0])
        return AtlReportError(CLSID_Model, L"Run requires a nonempty executable path.", IID_IModel, E_INVALIDARG);

    try
    {
        RunXinanjiangModel(argv[0]);
        return S_OK;
    }
    catch (const std::bad_alloc&)
    {
        return AtlReportError(CLSID_Model, L"Insufficient memory to run the model.", IID_IModel, E_OUTOFMEMORY);
    }
    catch (const std::exception& error)
    {
        return AtlReportError(CLSID_Model, error.what(), IID_IModel, E_FAIL);
    }
    catch (...)
    {
        return AtlReportError(CLSID_Model, L"Unexpected error running the model.", IID_IModel, E_UNEXPECTED);
    }
}
