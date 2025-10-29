function showAlert() {
  alert(
    "JavaScript is working! The static content module successfully served this JavaScript file."
  );
}

// Add some interactive behavior
document.addEventListener("DOMContentLoaded", function () {
  console.log("Static content module test page loaded successfully!");

  // Add a subtle animation to the button
  const button = document.querySelector("button");
  if (button) {
    button.addEventListener("mouseenter", function () {
      this.style.transform = "translateY(-2px)";
    });

    button.addEventListener("mouseleave", function () {
      this.style.transform = "translateY(0)";
    });
  }
});
