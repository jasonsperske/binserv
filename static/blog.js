document
  .getElementById("blogForm")
  .addEventListener("submit", async function (e) {
    e.preventDefault();

    const formData = new FormData(this);
    const data = new URLSearchParams();
    for (const [key, value] of formData) {
      data.append(key, value);
    }

    try {
      const response = await fetch("/blog/api/posts", {
        method: "POST",
        headers: {
          "Content-Type": "application/x-www-form-urlencoded",
        },
        body: data.toString(),
      });

      const result = await response.json();

      const messageDiv = document.getElementById("message");
      if (response.ok) {
        messageDiv.innerHTML =
          '<div class="message success">' + result.message + "</div>";
        document.getElementById("blogForm").reset();
      } else {
        messageDiv.innerHTML =
          '<div class="message error">' + result.message + "</div>";
      }
    } catch (error) {
      document.getElementById("message").innerHTML =
        '<div class="message error">Error: ' + error.message + "</div>";
    }
  });
