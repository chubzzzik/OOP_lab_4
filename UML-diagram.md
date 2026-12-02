```mermaid
classDiagram
    class LogLevel {
        <<enumeration>>
        INFO
        WARNING
        ERROR
        ALERT
    }

    class LogEvent {
        +string timestamp
        +LogLevel level
        +string source
        +string message
    }

    class ILogger {
        <<interface>>
        +~ILogger()
        +log(event)
        +setFormatter(formatter)
    }

    class ILogFormatter {
        <<interface>>
        +~ILogFormatter()
        +format(event) string
    }

    class ConsoleLogger {
        -unique_ptr~ILogFormatter~ formatter_
        +log(event)
        +setFormatter(formatter)
    }

    class FileLogger {
        -unique_ptr~ILogFormatter~ formatter_
        -ofstream file_
        +FileLogger(filename)
        +log(event)
        +setFormatter(formatter)
    }

    class NullLogger {
        +log(event)
        +setFormatter(formatter)
    }

    class LoggingProxy {
        -unique_ptr~ILogger~ currentLogger_
        +LoggingProxy(logger)
        +log(event)
        +setLogger(logger)
        +setFormatter(formatter)
        +setLoggerFromString(type, filename)
        +setFormatterFromString(type)
    }

    class TextFormatter {
        +format(event) string
    }

    class JsonFormatter {
        +format(event) string
    }

    class CsvFormatter {
        +format(event) string
    }

    class ShopFacade {
        -shared_ptr~ILogger~ logger_
        +processInput(input)
    }

    class OrderManager {
        -shared_ptr~ILogger~ logger_
        +createOrder(customer, region)
        +confirmPayment(orderId)
        +shipOrder(orderId)
        +cancelOrder(orderId)
    }

    class Warehouse {
        -shared_ptr~ILogger~ logger_
        +addProduct(product)
        +removeProduct(id)
        +moveProduct(id, other)
        +changePrice(id, newPrice)
        +changeQuantity(id, delta)
    }

    class Product
    class Order

    ILogger <|-- ConsoleLogger
    ILogger <|-- FileLogger
    ILogger <|-- NullLogger
    ILogger <|-- LoggingProxy

    ILogFormatter <|-- TextFormatter
    ILogFormatter <|-- JsonFormatter
    ILogFormatter <|-- CsvFormatter

    LoggingProxy *-- ILogger : currentLogger_
    ConsoleLogger *-- ILogFormatter : formatter_
    FileLogger *-- ILogFormatter : formatter_

    ShopFacade o-- ILogger : logger_
    OrderManager o-- ILogger : logger_
    Warehouse o-- ILogger : logger_

    LogEvent *-- LogLevel : level
    ILogger ..> LogEvent : log(event)
    ILogger ..> ILogFormatter : setFormatter(formatter)
    ILogFormatter ..> LogEvent : format(event)

    Warehouse o-- Product : products_
    Order o-- Product : items_

    note for Product "Свободный operator<< для вывода товара"
    note for Order "Свободный operator<< для вывода заказа"
    note for Warehouse "Свободный operator<< для вывода склада"
```
