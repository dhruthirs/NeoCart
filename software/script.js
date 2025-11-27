    // PRODUCT DATABASE
    const PRODUCT_DB = {
      "RFID1001": { name: "Milk", price: 40 },
      "RFID1002": { name: "Bread", price: 30 },
      "RFID1003": { name: "Eggs", price: 60 },
      "RFID1004": { name: "Rice", price: 80 },
      "RFID1005": { name: "Soap", price: 25 }
    };

    let bill = {};
    let lastTag = null;

    //  BILL LOGIC 
    function scanRFID(tagId) {
      if (PRODUCT_DB[tagId]) {
        const item = PRODUCT_DB[tagId];
        if (!bill[tagId]) {
          bill[tagId] = { ...item, qty: 1 };
        } else {
          bill[tagId].qty++;
        }
        updateTable();
      }
    }

    function updateTable() {
      const tbody = document.querySelector("#billTable tbody");
      tbody.innerHTML = "";
      let totalItems = 0, totalAmount = 0;
      for (let key in bill) {
        const item = bill[key];
        const row = `<tr>
          <td>${item.name}</td>
          <td>₹${item.price}</td>
          <td>${item.qty}</td>
          <td>₹${item.price * item.qty}</td>
        </tr>`;
        tbody.innerHTML += row;
        totalItems += item.qty;
        totalAmount += item.price * item.qty;
      }
      document.getElementById("totalItems").innerText = "Total Items: " + totalItems;
      document.getElementById("totalAmount").innerText = "Total Amount: ₹" + totalAmount;
    }

    function printBill() {
      let receiptHTML = `
        <h2>🛒 Smart Trolley Receipt</h2>
        <p>${new Date().toLocaleString()}</p>
        <hr>
        <table border="1" cellspacing="0" cellpadding="5" width="100%">
          <tr><th>Item</th><th>Price</th><th>Qty</th><th>Total</th></tr>`;
      for (let key in bill) {
        const item = bill[key];
        receiptHTML += `<tr>
          <td>${item.name}</td>
          <td>₹${item.price}</td>
          <td>${item.qty}</td>
          <td>₹${item.price * item.qty}</td>
        </tr>`;
      }
      receiptHTML += `</table><hr>
        <p><b>${document.getElementById("totalItems").innerText}</b></p>
        <p><b>${document.getElementById("totalAmount").innerText}</b></p>
        <p>✔ Thank you for shopping!</p>
      `;
      const win = window.open("", "Print", "width=400,height=600");
      win.document.write(receiptHTML);
      win.print();
      win.close();
    }

    function resetBill() {
      bill = {};
      lastTag = null;
      document.querySelector("#billTable tbody").innerHTML = "";
      document.getElementById("totalItems").innerText = "Total Items: 0";
      document.getElementById("totalAmount").innerText = "Total Amount: ₹0";
    }

    
    const BLYNK_TOKEN = "YOUR_AUTH_TOKEN"; //  replace with your token
    const VIRTUAL_PIN = "V1"; // ESP32 writes RFID tag IDs here

    async function fetchBlynkData() {
      try {
        const res = await fetch(`https://blynk.cloud/external/api/get?token=${BLYNK_TOKEN}&${VIRTUAL_PIN}`);
        const tagId = await res.text();
        if(tagId && tagId !== "null" && tagId !== lastTag) {
          lastTag = tagId;
          scanRFID(tagId.trim());
        }
      } catch(e) {
        console.error("Blynk fetch error", e);
      }
    }
    setInterval(fetchBlynkData, 2000);

    //  DATE/TIME 
    function updateDateTime() {
      document.getElementById("dateTime").innerText = new Date().toLocaleString();
    }
    setInterval(updateDateTime, 1000);
    updateDateTime();