import java.util.*;

class Stock {
    String symbol;
    String name;
    double price;

    Stock(String symbol, String name, double price) {
        this.symbol = symbol;
        this.name = name;
        this.price = price;
    }
}

class Portfolio {
    Map<String, Integer> holdings;
    double cash;

    Portfolio(double initialCash) {
        holdings = new HashMap<>();
        cash = initialCash;
    }

    void buyStock(Stock stock, int quantity) {
        if (quantity <= 0) {
            System.out.println("Quantity must be positive!");
            return;
        }
        double cost = stock.price * quantity;
        if (cash >= cost) {
            cash -= cost;
            holdings.put(stock.symbol, holdings.getOrDefault(stock.symbol, 0) + quantity);
            System.out.println("Bought " + quantity + " shares of " + stock.symbol);
        } else {
            System.out.println("Not enough cash to complete purchase.");
        }
    }

    void sellStock(Stock stock, int quantity) {
        if (quantity <= 0) {
            System.out.println("Quantity must be positive!");
            return;
        }
        if (holdings.containsKey(stock.symbol) && holdings.get(stock.symbol) >= quantity) {
            double revenue = stock.price * quantity;
            cash += revenue;
            int owned = holdings.get(stock.symbol);
            if (owned - quantity == 0) {
                holdings.remove(stock.symbol);
            } else {
                holdings.put(stock.symbol, owned - quantity);
            }
            System.out.println("Sold " + quantity + " shares of " + stock.symbol);
        } else {
            System.out.println("Not enough shares to sell.");
        }
    }

    void viewPortfolio(Map<String, Stock> market) {
        System.out.println("Cash balance: $" + cash);
        double totalValue = cash;
        for (String symbol : holdings.keySet()) {
            int qty = holdings.get(symbol);
            double value = qty * market.get(symbol).price;
            totalValue += value;
            System.out.println(symbol + ": " + qty + " shares, Value: $" + value);
        }
        System.out.println("Total Portfolio Value: $" + totalValue);
    }
}

class Market {
    Map<String, Stock> stocks;

    Market() {
        stocks = new HashMap<>();
        stocks.put("AAPL", new Stock("AAPL", "Apple Inc.", 150.0));
        stocks.put("GOOG", new Stock("GOOG", "Alphabet Inc.", 2800.0));
        stocks.put("TSLA", new Stock("TSLA", "Tesla Inc.", 700.0));
        stocks.put("AMZN", new Stock("AMZN", "Amazon.com Inc.", 3400.0));
    }

    void viewMarket() {
        for (Stock stock : stocks.values()) {
            System.out.println(stock.symbol + " (" + stock.name + "): $" + stock.price);
        }
    }

    void simulateMarket() {
        Random rand = new Random();
        for (Stock stock : stocks.values()) {
            double change = 0.95 + (1.05 - 0.95) * rand.nextDouble();
            stock.price *= change;
        }
    }
}

public class StockMarketSimulator {
    public static void main(String[] args) {
        try (Scanner scanner = new Scanner(System.in)) {
            Market market = new Market();
            Portfolio portfolio = new Portfolio(10000.0);

            while (true) {
                System.out.println("\n1. View Market\n2. Buy Stock\n3. Sell Stock\n4. View Portfolio\n5. Simulate Market\n6. Exit");
                int choice = scanner.nextInt();
                scanner.nextLine();

                switch (choice) {
                    case 1:
                        market.viewMarket();
                        break;
                    case 2:
                        System.out.print("Enter stock symbol: ");
                        String buySymbol = scanner.nextLine().toUpperCase();
                        if (market.stocks.containsKey(buySymbol)) {
                            System.out.print("Enter quantity: ");
                            int buyQty = scanner.nextInt();
                            portfolio.buyStock(market.stocks.get(buySymbol), buyQty);
                        } else {
                            System.out.println("Stock not found.");
                        }
                        break;
                    case 3:
                        System.out.print("Enter stock symbol: ");
                        String sellSymbol = scanner.nextLine().toUpperCase();
                        if (market.stocks.containsKey(sellSymbol)) {
                            System.out.print("Enter quantity: ");
                            int sellQty = scanner.nextInt();
                            portfolio.sellStock(market.stocks.get(sellSymbol), sellQty);
                        } else {
                            System.out.println("Stock not found.");
                        }
                        break;
                    case 4:
                        portfolio.viewPortfolio(market.stocks);
                        break;
                    case 5:
                        market.simulateMarket();
                        System.out.println("Market simulated. Prices updated.");
                        break;
                    case 6:
                        System.out.println("Exiting... Goodbye!");
                        return;
                    default:
                        System.out.println("Invalid choice. Try again.");
                }
            }
        }
    }
}