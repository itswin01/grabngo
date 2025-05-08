# Rishabh's Hotel Takeaway System

A complete hotel takeaway system with both frontend and backend components.

## Project Structure

```
.
├── backend/               # Backend code
│   ├── app.py            # Flask application
│   ├── server.py         # Server configuration
│   ├── hotel_takeaway_system.c  # C backend
│   └── hotel_takeaway_systems.dll  # Compiled C library
├── static/               # Static files
│   ├── css/             # CSS files
│   ├── js/              # JavaScript files
│   └── images/          # Image files
├── templates/           # HTML templates
└── requirements.txt     # Python dependencies
```

## Prerequisites

- Python 3.8 or higher
- GCC compiler (for C backend)
- Node.js (for frontend development)

## Installation

1. Clone the repository:
```bash
git clone <repository-url>
cd rishabh-hotel-takeaway
```

2. Install Python dependencies:
```bash
pip install -r requirements.txt
```

3. Compile the C backend (if needed):
```bash
cd backend
gcc -shared -o hotel_takeaway_systems.dll hotel_takeaway_system.c
```

## Running the Application

1. Start the Flask backend:
```bash
cd backend
python app.py
```

2. Open your browser and navigate to:
```
http://localhost:5000
```

## Features

- User Authentication (Customer/Admin)
- Menu Management
- Order Processing
- Cart System
- Order History
- Sales Reports
- Feedback System

## Default Users

- Admin:
  - Username: admin
  - Password: admin123

- Staff:
  - Username: staff
  - Password: staff123

## Development

### Frontend Development

The frontend uses:
- Bootstrap 5 for styling
- Font Awesome for icons
- Vanilla JavaScript for functionality

### Backend Development

The backend consists of:
- Flask (Python) for the web server
- C library for core functionality
- SQLite for data storage

## API Documentation

The API endpoints are available at `/api/`:

- Authentication:
  - POST `/api/login`
  - POST `/api/logout`
  - GET `/api/user`

- Menu:
  - GET `/api/menu`
  - GET `/api/menu-item/<id>`

- Orders:
  - POST `/api/create-order`
  - GET `/api/orders`
  - GET `/api/order/<id>`
  - POST `/api/update-order-status`

- Admin:
  - GET `/api/admin/sales-report`
  - POST `/api/add-category`
  - POST `/api/add-menu-item`

## Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the LICENSE file for details. 