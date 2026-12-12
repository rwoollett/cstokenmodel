#include "ClientCS.h"
#include "pq.h"
#include <unordered_map>
#include "timestamp/timestamp.h"

#ifdef NDEBUG
#define D(x)
#else
#define D(x) x
#endif
using namespace Timestamp;

#ifdef LIBPQ_FOUND
namespace CSTokenModel::PG
{
  std::unordered_map<std::string, int> mapFieldCols(PGresult *res, int nCols)
  {
    std::unordered_map<std::string, int> fieldColumns{};
    for (int i = 0; i < nCols; i++)
    {
      const char *field_name = PQfname(res, i);
      fieldColumns[std::string(field_name)] = i;
    }
    return fieldColumns;
  };

  auto const getStringFromResRowByKey = [](
                                            PGresult *res,
                                            int rowIndex,
                                            const std::unordered_map<std::string, int> &fieldColumns,
                                            const std::string &key) -> std::string
  {
    auto it = fieldColumns.find(key);
    if (it == fieldColumns.end())
      throw std::string("Field not matched for " + key);
    return std::string(PQgetvalue(res, rowIndex, fieldColumns.at(key)));
  };

  CSTokenModel::ClientCS ClientCS::fromPGRes(PGresult *res, int nCols, int rowIndex)
  {
    CSTokenModel::ClientCS clientCS{};
    auto fieldColumns = mapFieldCols(res, nCols);
    auto const getString = [res, rowIndex, &fieldColumns](const std::string &key)
    {
      return getStringFromResRowByKey(res, rowIndex, fieldColumns, key);
    };

    try
    {
      // D(std::cerr << "connected bool from pq: " << getString("connected") << std::endl;)
      clientCS.name = getString("name");
      clientCS.host = getString("host");
      clientCS.ip = getString("ip");
      clientCS.connected = (getString("connected") == "t");
      clientCS.processId = getString("processId");
      clientCS.connectedAt = getString("connectedAt");
      clientCS.disconnectedAt = getString("disconnectedAt");
      auto tpOptCA = parseDate(getString("connectedAt"));
      auto tpOptDA = parseDate(getString("disconnectedAt"));
      if (tpOptCA)
        clientCS.tpConnectedAt = *tpOptCA;
      if (tpOptDA)
        clientCS.tpDisconnectedAt = *tpOptDA;

      // clientCS.parentId = std::atoi(getString("parentId").c_str());
      // clientCS.clientIp = getString("clientIp");
    }
    catch (const std::string &e)
    {
      throw e;
    }
    catch (...)
    {
      throw "error in fromPQRes";
    }

    return clientCS;
  }

  CSTokenModel::ClientConnectCS ClientConnectCS::fromPGRes(PGresult *res, int nCols, int rowIndex)
  {

    CSTokenModel::ClientConnectCS clientLastSeen{};
    auto fieldColumns = mapFieldCols(res, nCols);
    auto const getString = [res, rowIndex, &fieldColumns](const std::string &key)
    {
      return getStringFromResRowByKey(res, rowIndex, fieldColumns, key);
    };

    try
    {
      clientLastSeen.sourceIp = getString("sourceIp");
      clientLastSeen.connected = (getString("connected") == "t");
      clientLastSeen.processId = getString("processId");
      clientLastSeen.connectedAt = getString("connectedAt");
      auto tpOptCA = parseDate(getString("connectedAt"));
      if (tpOptCA)
        clientLastSeen.tpConnectedAt = *tpOptCA;
    }
    catch (const std::string &e)
    {
      throw e;
    }
    catch (...)
    {
      throw "error in fromConnectPQRes";
    }

    return clientLastSeen;
  }

  CSTokenModel::ClientDisconnectCS ClientDisconnectCS::fromPGRes(PGresult *res, int nCols, int rowIndex)
  {

    CSTokenModel::ClientDisconnectCS clientDisconnectCS{};
    auto fieldColumns = mapFieldCols(res, nCols);
    auto const getString = [res, rowIndex, &fieldColumns](const std::string &key)
    {
      return getStringFromResRowByKey(res, rowIndex, fieldColumns, key);
    };

    try
    {
      clientDisconnectCS.sourceIp = getString("sourceIp");
      clientDisconnectCS.connected = (getString("connected") == "t");
      clientDisconnectCS.disconnectedAt = getString("disconnectedAt");
      auto tpOptCA = parseDate(getString("disconnectedAt"));
      if (tpOptCA)
        clientDisconnectCS.tpDisconnectedAt = *tpOptCA;
    }
    catch (const std::string &e)
    {
      throw e;
    }
    catch (...)
    {
      throw "error in fromConnectPQRes";
    }

    return clientDisconnectCS;
  }

  CSTokenModel::ClientLastSeen ClientLastSeen::fromPGRes(PGresult *res, int nCols, int rowIndex)
  {

    CSTokenModel::ClientLastSeen clientLastSeen{};
    auto fieldColumns = mapFieldCols(res, nCols);
    auto const getString = [res, rowIndex, &fieldColumns](const std::string &key)
    {
      return getStringFromResRowByKey(res, rowIndex, fieldColumns, key);
    };

    try
    {
      clientLastSeen.sourceIp = getString("sourceIp");
      clientLastSeen.processId = getString("processId");
      clientLastSeen.lastSeenAt = getString("lastSeenAt");
      auto tpOptLS = parseDate(getString("lastSeenAt"));
      if (tpOptLS)
        clientLastSeen.tpLastSeenAt = *tpOptLS;
    }
    catch (const std::string &e)
    {
      throw e;
    }
    catch (...)
    {
      throw "error in fromConnectPQRes";
    }

    return clientLastSeen;
  }

} // namespace Model::PG
#endif // LIBPQ_FOUND